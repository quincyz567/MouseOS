#include "flight_radar.h"
#include "../utility.h"
#include "app_context.h"
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>
#include <StreamUtils.h>
#include <cmath>
#include <cstring>

FlightRadar::FlightRadar(AppContext& context) : App("FlightRadar", context) {
    context_.client.setInsecure();
    http.setReuse(true);
}

void FlightRadar::start() {
    flights_.reserve(size_);
    last_update_time_ = context_.uptime;
    last_cache_time_ = context_.uptime;
    fetchBasicInfo();
    fetchRouteInfo();
    updateIdx();
    context_.display.requestRefresh();
}

void FlightRadar::run() {

    bool to_left = context_.joy.toLeft();
    bool dirty = false;

    if (!flights_.empty() && (to_left || context_.joy.toRight())) {
        switchActiveFlight(to_left);
        dirty = true;
    }

    if (context_.buttonA.justReleased()) {

    }

    if (context_.uptime - last_update_time_ >= update_inverval_) {
        last_update_time_ = context_.uptime;

        fetchBasicInfo();
        updateIdx();
        dirty = true;
    }

    if (context_.uptime - last_cache_time_ >= cache_interval) {
        last_cache_time_ = context_.uptime;
        fetchRouteInfo();
        dirty = true;
    }

    if (dirty)
        context_.display.requestRefresh();
}

void FlightRadar::stop() {
    http.end();
    context_.client.stop();

    route_http.end();
    route_client.stop();

    std::vector<Flight>().swap(flights_);

    active_hex_ = 0;
    active_idx_ = 0;

    last_update_time_ = 0;
    last_cache_time_ = 0;
}

void FlightRadar::prepareScreenshot() {
    http.end();
    context_.client.stop();

    route_http.end();
    route_client.stop();
}

void FlightRadar::render(Display& display) {

    switch (page_) {
        case Page::Radar:
            renderGraph(display);
            break;
        case Page::Settings:

            break;
    }
}

void FlightRadar::updateIdx() {
    if (flights_.empty()) {
        active_hex_ = 0;
        active_idx_ = 0;
        return;
    }

    for (size_t i = 0; i < flights_.size(); ++i) {
        if (flights_[i].hex == active_hex_) {
            active_idx_ = i;
            return;
        }
    }

    active_hex_ = flights_[0].hex;
    active_idx_ = 0;
}

void FlightRadar::switchActiveFlight(bool left) {
    if (flights_.empty()) {
        active_hex_ = 0;
        active_idx_ = 0;
        return;
    }

    if (left) {
        active_idx_ = (active_idx_ + 1) % flights_.size();
    } else {
        active_idx_ = (active_idx_ - 1 + flights_.size()) % flights_.size();
    }
    active_hex_ = flights_[active_idx_].hex;
}

bool FlightRadar::requstBasicInfo() {

    failed_size = 0;

    char url[128];
    snprintf(url, sizeof(url),
             "https://opendata.adsb.fi/api/v3/lat/%.2f/lon/%.2f/dist/%d",
             obs_lat_, obs_lon_, range_);

    Serial.println(url);

    http.begin(context_.client, url);
    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");
    http.setTimeout(10000);

    // REQUIRED: collect Transfer-Encoding for chunked steam decoding
    // DO NOT REMOVE.
    const char* keys[] = {"Transfer-Encoding"};
    http.collectHeaders(keys, 1);

    int status = http.GET();
    Serial.println(http.getSize());

    if (status != 200) {
        Serial.println("[ERROR] HTTP error" + String(status));
        printMemInfo();
        context_.client.stop();
        http.end();
        return false;
    }

    Stream& raw_stream = http.getStream();
    ChunkDecodingStream decoded_stream(raw_stream);
    Stream& response_stream =
        http.header("Transfer-Encoding") == "chunked"
            ? static_cast<Stream&>(decoded_stream)
            : raw_stream;

    JsonDocument filter;
    filter["hex"] = true;
    filter["flight"] = true;
    filter["t"] = true;
    filter["gs"] = true;
    filter["track"] = true;
    filter["alt_baro"] = true;
    filter["dst"] = true;
    filter["dir"] = true;
    filter["lat"] = true;
    filter["lon"] = true;
    filter.shrinkToFit();

    // ReadLoggingStream logging_stream(response_stream, Serial);

    raw_stream.setTimeout(10000);
    response_stream.setTimeout(10000);

    float scale = 55.0f / range_;

    JsonDocument doc;
    if (!response_stream.find("\"ac\":[")) {
        http.end();
        context_.client.stop();
        return false;
    }
    flights_.clear();

    do {

        DeserializationError error = deserializeJson(doc, response_stream, DeserializationOption::Filter(filter));

        if (error) {
            Serial.println("[ERROR] Json error");
            Serial.println(error.c_str());
            if (error == DeserializationError::IncompleteInput) {
                Serial.printf("Available: %d\n", raw_stream.available());

                delay(500);

                Serial.printf("Available after 500ms: %d\n",
                              raw_stream.available());

                Serial.printf("Connected: %d\n", context_.client.connected());
            }
            printMemInfo();
            flights_.clear();
            context_.client.stop();
            http.end();
            return false;
        }

        JsonObject flight = doc.as<JsonObject>();

        if (flight.isNull()) {
            continue;
        }


        Flight f{};

        f.hex = strtoul(flight["hex"] | "0", nullptr, 16);

        snprintf(f.flight, sizeof(f.flight), "%s", flight["flight"] | "NULL");

        snprintf(f.type, sizeof(f.type), "%s", flight["t"] | "NULL");

        if (flight["alt_baro"].is<const char*>()) {
            f.alt = 0; // Ground
        } else {
            f.alt = flight["alt_baro"] | 0;
        }

        f.gs = flight["gs"];

        f.track = flight["track"];

        f.dst = flight["dst"];
        f.dir = flight["dir"];

        f.lat = flight["lat"];
        f.lon = flight["lon"];

        float radius = scale * f.dst;
        if (radius + plane_circle_radius_ >= 55)
            continue;

        flights_.push_back(f);

        // ONLY store what we want, discard the rest of them...
        if (flights_.size() >= size_) {
            break;
        }

    } while (response_stream.findUntil(",", "]"));

    Serial.println(flights_.size());

    http.end();

    return true;
}

bool FlightRadar::fetchBasicInfo() {
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying Basic" + String(i) + " time========");
        if (requstBasicInfo()) {
            return true;
        }
        delay(500);
    }

    Serial.println("[ERROR] Fucking request failure! Have retried 3 times!");
    printMemInfo();
    return false;
}

bool FlightRadar::requestRouteInfo() {

    failed_size = 0;

    JsonDocument body;
    JsonArray planes = body["planes"].to<JsonArray>();

    for (const auto& flight : flights_) {
        if (strcmp(flight.flight, "NULL") == 0 || find(flight.flight))
            continue;

        JsonObject plane = planes.add<JsonObject>();
        plane["callsign"] = flight.flight;
        plane["lat"] = flight.lat;
        plane["lng"] = flight.lon;
    }

    if (planes.size() == 0) {
        return true;
    }

    route_http.begin(route_client, "http://adsb.im/api/0/routeset");
    route_http.setUserAgent("MouseOS/1.0 (contact: qianbiaozhao92@gmail.com)");
    route_http.addHeader("Content-Type", "application/json");
    route_http.setTimeout(10000);

    // REQUIRED: collect Transfer-Encoding for chunked steam decoding
    // DO NOT REMOVE.
    const char* keys[] = {"Transfer-Encoding"};
    route_http.collectHeaders(keys, 1);

    int status;
    {
        String payload;
        serializeJson(body, payload);
        body.clear();

        status = route_http.POST(std::move(payload));
    }

    if (status != 200) {
        Serial.println("[ERROR] HTTP error" + String(status));
        printMemInfo();
        route_client.stop();
        route_http.end();
        return false;
    }

    Stream& raw_stream = route_http.getStream();
    ChunkDecodingStream decoded_stream(raw_stream);
    Stream& response_stream =
        route_http.header("Transfer-Encoding") == "chunked"
            ? static_cast<Stream&>(decoded_stream)
            : raw_stream;

    JsonDocument filter;
    filter["airport_codes"] = true;
    filter["callsign"] = true;
    filter["plausible"] = true;
    filter.shrinkToFit();

    // ReadLoggingStream logging_stream(response_stream, Serial);

    raw_stream.setTimeout(10000);
    response_stream.setTimeout(10000);

    JsonDocument result;

    response_stream.find("[");

    do {

        DeserializationError error = deserializeJson(result, response_stream, DeserializationOption::Filter(filter));

        if (error) {
            Serial.println("[ERROR] Json error");
            Serial.println(error.c_str());
            if (error == DeserializationError::IncompleteInput) {
                Serial.printf("Available: %d\n", raw_stream.available());

                delay(500);

                Serial.printf("Available after 500ms: %d\n",
                              raw_stream.available());

                Serial.printf("Connected: %d\n", context_.client.connected());
            }
            printMemInfo();
            route_client.stop();
            route_http.end();
            return false;
        }

        JsonObject route = result.as<JsonObject>();

        const char* airports = route["airport_codes"];
        const char* callsign = route["callsign"];
        bool is_plausible = route["plausible"] | false;

        if (!airports || !callsign || !is_plausible)
            continue;

        size_t len = strlen(airports);

        if (len < 9)
            continue;

        Route r{};
        strlcpy(r.flight, callsign, sizeof(r.flight));
        memcpy(r.origin, airports, 4);
        memcpy(r.dest, airports + len - 4, 4);
        insert(r);

    } while (response_stream.findUntil(",", "]"));

    route_http.end();

    return true;
}

bool FlightRadar::fetchRouteInfo() {
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying Route" + String(i) + " time========");
        if (requestRouteInfo()) {
            return true;
        }
        delay(500);
    }

    Serial.println("[ERROR] Fucking request failure! Have retried 3 times!");
    printMemInfo();
    return false;
}

void FlightRadar::renderAllPlanes(Display& display) {

    if (flights_.empty())
        return;

    for (size_t i = 0; i < flights_.size(); ++i) {
        if (i != active_idx_) {
            renderPlane(display, flights_[i], FLIGHT_GREEN);
        }
    }
    renderPlane(display, flights_[active_idx_], FLIGHT_YELLOE);
}

void FlightRadar::renderPlane(Display& display, const Flight& flight, uint16_t color) {

    // unit: xx pixels per nm
    float scale = 55.0f / range_;
    float radius = scale * flight.dst;

    float theta = flight.dir * DEG_TO_RAD;

    // radar center
    int16_t x0 = 60;
    int16_t y0 = 64;

    // plane position
    int16_t x = x0 + roundf(radius * sinf(theta));
    int16_t y = y0 - roundf(radius * cosf(theta));

    float theta1 = flight.track * DEG_TO_RAD;
    float theta2 = theta1 + 120.0f * DEG_TO_RAD;
    float theta3 = theta1 + 240.0f * DEG_TO_RAD;

    // Dots on circle
    int16_t x1 = x + roundf(plane_circle_radius_ * sinf(theta1));
    int16_t y1 = y - roundf(plane_circle_radius_ * cosf(theta1));

    int16_t x2 = x + roundf(plane_circle_radius_ * sinf(theta2));
    int16_t y2 = y - roundf(plane_circle_radius_ * cosf(theta2));

    int16_t x3 = x + roundf(plane_circle_radius_ * sinf(theta3));
    int16_t y3 = y - roundf(plane_circle_radius_ * cosf(theta3));

    // display.getDisplay().drawTriangle(x1, y1, x2, y2, x3, y3, color);

    // Radar display style with a track vector
    display.getDisplay().fillRect(x - 1, y - 1, 3, 3, color);
    display.getDisplay().drawLine(x, y, x1, y1, color);

    
    // Radar display style Diamond
    // display.getDisplay().drawLine(x, y - 2, x - 2, y, color);
    // display.getDisplay().drawLine(x, y - 2, x + 2, y, color);
    // display.getDisplay().drawLine(x, y + 2, x - 2, y, color);
    // display.getDisplay().drawLine(x, y + 2, x + 2, y, color);







    


    // Plane
    // display.getDisplay().drawLine(x1, y1, x2, y2, color);
    // display.getDisplay().drawLine(x1, y1, x3, y3, color);

    // if (color == FLIGHT_YELLOE) {
    //     renderRect(display, color, x1, y1, x2, y2, x3, y3);
    // }
}

void FlightRadar::renderSideInfo(Display& display) {
    if (flights_.empty()) {
        flight_sign_.render(display, "----");
        range_view_.render(display, String(range_) + "NM");
        obs_pt_view_.render(display, "VHHH");

        type_view_.render(display, "----");
        ori_view_.render(display, "----");
        dest_view_.render(display, "----");
        gs_view_.render(display, "----");
        alt_view_.render(display, "----");
        return;
    }

    flight_sign_.render(display, flights_[active_idx_].flight);
    range_view_.render(display, String(range_) + "NM");
    obs_pt_view_.render(display, "VHHH");
    flight_num_view_.render(display, String(flights_.size()));

    type_view_.render(display, flights_[active_idx_].type);

    const Route* route = find(flights_[active_idx_].flight);
    ori_view_.render(display, route ? route->origin : "----");
    dest_view_.render(display, route ? route->dest : "----");

    gs_view_.render(display, String(flights_[active_idx_].gs) + "KT");
    alt_view_.render(display, String(flights_[active_idx_].alt));
    alt_view_tag_.render(display, "FT");
}

void FlightRadar::renderGraph(Display& display) {

    // Circles
    display.getDisplay().drawCircle(60, 64, circle_radius_, FLIGHT_DARK_GREEN);
    display.getDisplay().drawCircle(60, 64, circle_radius_ / 2, FLIGHT_DARK_GREEN);

    // Horizontal and Vertical dashes
    for (uint8_t x = 60 - circle_radius_; x < 60 + circle_radius_; x += 6) {
        display.getDisplay().drawFastHLine(x, 64, 3, FLIGHT_DARK_GREEN);
    }
    for (uint8_t y = 64 - circle_radius_; y < 64 + circle_radius_; y += 6) {
        display.getDisplay().drawFastVLine(60, y, 3, FLIGHT_DARK_GREEN);
    }

    // Center
    display.getDisplay().drawFastHLine(58, 64, 5, ST7735_WHITE);
    display.getDisplay().drawFastVLine(60, 62, 5, ST7735_WHITE);

    // Divider
    display.getDisplay().drawFastVLine(120, 18, 98, FLIGHT_GRAY);

    renderAllPlanes(display);

    renderSideInfo(display);
}

void FlightRadar::renderRect(Display& display, uint16_t color, uint16_t x1, uint16_t y1,
                             uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3) {

    // Box
    uint16_t x_min = std::min(x1, std::min(x2, x3));
    uint16_t y_min = std::min(y1, std::min(y2, y3));

    uint16_t x_max = std::max(x1, std::max(x2, x3));
    uint16_t y_max = std::max(y1, std::max(y2, y3));

    display.getDisplay().drawRect(x_min - box_padding_, y_min - box_padding_,
                                  x_max - x_min + 1 + 2 * box_padding_,
                                  y_max - y_min + 1 + 2 * box_padding_, color);
}

void FlightRadar::renderSettingPage(Display& display) {
    
}

size_t FlightRadar::hash(const char* flight) {
    uint32_t h = 2166136261u;

    while (*flight) {
        h ^= static_cast<uint8_t>(*flight++);
        h *= 16777619u;
    }

    return h & (cache_size_ - 1);
}

Route* FlightRadar::find(const char* flight) {
    Route& r = cache_routes_[hash(flight)];

    if (strcmp(r.flight, flight) == 0)
        return &r;

    return nullptr;
}

void FlightRadar::insert(const Route& r) {
    cache_routes_[hash(r.flight)] = r;
}