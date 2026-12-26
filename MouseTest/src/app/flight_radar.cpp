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

FlightRadar::FlightRadar(AppContext& context) : App("FlightRadar", context) {
    client.setInsecure();
    http.setReuse(true);
}

void FlightRadar::start() {
    flights_.reserve(size_);
    last_update_time_ = context_.uptime;
    fetchBasicInfo();
    updateIdx();
    renderGraph(context_.display);
}

void FlightRadar::run() {

    // Update radar every 10s

    bool to_left = context_.joy.toLeft();

    if (!flights_.empty() && (to_left || context_.joy.toRight())) {
        // Make curr plane green and clear box
        // renderPlane(context_.display, flights_[active_idx_], FLIGHT_GREEN);

        switchActiveFlight(to_left);
        renderSideInfo(context_.display);
        renderGraph(context_.display);

        // Make curr plane yellow and add box
        // renderPlane(context_.display, flights_[active_idx_], FLIGHT_YELLOE);
    }

    if (context_.uptime - last_update_time_ >= 10000) {
        last_update_time_ = context_.uptime;

        if (fetchBasicInfo()) {
            updateIdx();
            renderGraph(context_.display);
        }
    }
}

void FlightRadar::stop() {
    http.end();
    client.stop();

    std::vector<Flight>().swap(flights_);

    active_hex_ = 0;
    active_route_.clear();

    range_ = 50;
    last_update_time_ = 0;
}

void FlightRadar::prepareScreenshot() {
    http.end();
    client.stop();
}

void FlightRadar::renderScreenshot(Display& display) {
    renderGraph(display);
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
    char url[128];
    snprintf(url, sizeof(url),
             "https://opendata.adsb.fi/api/v3/lat/%.2f/lon/%.2f/dist/%d",
             obs_lat_, obs_lon_, range_);

    Serial.println(url);

    http.begin(client, url);
    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");
    http.setTimeout(10000);

    // REQUIRED: collect Transfer-Encoding for chunked steam decoding
    // DO NOT REMOVE.
    const char* keys[] = {"Transfer-Encoding"};
    http.collectHeaders(keys, 1);

    int status = http.GET();

    if (status != 200) {
        Serial.println("[ERROR] HTTP error" + String(status));
        printMemInfo();
        client.stop();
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
    filter["ac"][0]["hex"] = true;
    filter["ac"][0]["flight"] = true;
    filter["ac"][0]["t"] = true;
    filter["ac"][0]["gs"] = true;
    filter["ac"][0]["track"] = true;
    filter["ac"][0]["alt_baro"] = true;
    filter["ac"][0]["dst"] = true;
    filter["ac"][0]["dir"] = true;

    // ReadLoggingStream logging_stream(response_stream, Serial);

    raw_stream.setTimeout(10000);
    response_stream.setTimeout(10000);

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response_stream, DeserializationOption::Filter(filter));

    Serial.println();
    Serial.println(error.c_str());

    if (error) {
        Serial.println("[ERROR] Json error");
        Serial.println(error.c_str());
        printMemInfo();
        client.stop();
        http.end();
        return false;
    }

    JsonArray flight_json_arrry = doc["ac"];

    if (flight_json_arrry.isNull()) {
        Serial.println("[ERROR] Json is null");
        client.stop();
        http.end();
        return false;
    }

    float scale = 55.0f / range_;
    std::vector<Flight> flights;
    flights.reserve(size_);

    for (const auto& flight : flight_json_arrry) {

        if (flight.isNull()) {
            continue;
        }

        // ONLY store what we want, discard the rest of them...
        if (flights.size() >= size_) {
            break;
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

        float radius = scale * f.dst;
        if (radius + plane_circle_radius_ >= 55)
            continue;

        flights.push_back(f);
    }

    Serial.println(flights.size());

    http.end();

    flights_ = std::move(flights);
    return true;
}

bool FlightRadar::fetchBasicInfo() {
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying " + String(i) + " time========");
        if (requstBasicInfo()) {
            return true;
        }
        delay(500);
    }

    Serial.println("[ERROR] Fucking request failure! Have retried 3 times!");
    printMemInfo();
    return false;
}

void FlightRadar::renderAllPlanes(Display& display) {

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

    int16_t x1 = x + roundf(plane_circle_radius_ * sinf(theta1));
    int16_t y1 = y - roundf(plane_circle_radius_ * cosf(theta1));

    int16_t x2 = x + roundf(plane_circle_radius_ * sinf(theta2));
    int16_t y2 = y - roundf(plane_circle_radius_ * cosf(theta2));

    int16_t x3 = x + roundf(plane_circle_radius_ * sinf(theta3));
    int16_t y3 = y - roundf(plane_circle_radius_ * cosf(theta3));

    // display.getDisplay().drawTriangle(x1, y1, x2, y2, x3, y3, color);

    // Plane
    display.getDisplay().drawLine(x1, y1, x2, y2, color);
    display.getDisplay().drawLine(x1, y1, x3, y3, color);


    if (color == FLIGHT_YELLOE) {
        renderRect(display, color, x1, y1, x2, y2, x3, y3);
    }

}

void FlightRadar::renderSideInfo(Display& display) {
    flight_sign_.render(display, flights_[active_idx_].flight);
    range_view_.render(display, String(range_) + "NM");
    obs_pt_view_.render(display, "KCMI");

    type_view_.render(display, flights_[active_idx_].type);
    ori_view_.render(display, "ORD");
    dest_view_.render(display, "HKG");
    gs_view_.render(display, String(flights_[active_idx_].gs));
    alt_view_.render(display, String(flights_[active_idx_].alt));
}

void FlightRadar::renderGraph(Display& display) {
    display.getDisplay().fillCircle(60, 64, circle_radius_ + 4, ST7735_BLACK);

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