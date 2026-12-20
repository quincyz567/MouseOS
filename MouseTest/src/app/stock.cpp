#include "stock.h"
#include "../drivers/display.h"
#include "../service/time_service.h"
#include "../ui/chart_view.hpp"
#include "../ui/text_view.h"
#include "../ui/view.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>
#include <StreamUtils.h>

StockChart::StockChart() : App("Stock") {
    client.setInsecure();
    http.setReuse(true);
}

void StockChart::start(AppContext& context) {
    curr_active_prices_.reserve(393);

    renderActiveSymbol(context.display);
    renderArrows(context.display);
}

void StockChart::run(AppContext& context) {

    // Update chart, price and chg
    // else if 5s, ONLY update price and chg
    if (context.joy.isLeft()) {
        switchSymbol(context.display, true);
        last_min_time = context.uptime;
        last_price_time = context.uptime;
    } else if (context.joy.isRight()) {
        switchSymbol(context.display, false);
        last_min_time = context.uptime;
        last_price_time = context.uptime;
    } else if (context.uptime - last_min_time >= 60000) {
        last_min_time = context.uptime;
        last_price_time = context.uptime;
        renderActiveSymbol(context.display);
    } else if (context.uptime - last_price_time >= 5000) {
        last_price_time = context.uptime;
        renderActivePriceAndChg(context.display);
    }
}

 void StockChart::stop(AppContext& context) {
    context.display.getDisplay().fillScreen(BIOS_BLUE);

    http.end();
    client.stop();
    
    std::vector<float>().swap(curr_active_prices_);

    curr_active_stock_meta_.clear();

    curr_active_symbol_ = 0;
    last_min_time = 0;
    last_price_time = 0;

    color_ = ST7735_ORANGE;

    decltype(error_collection){}.swap(error_collection);
    decltype(other_json_error){}.swap(other_json_error);
 }




void StockChart::renderActivePriceAndChg(Display& display) {

    bool request_success = false;
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying " + String(i) + " time========");
        if (fetchPriceAndChg()) {
            request_success = true;
            break;
        }
        delay(500);
    }

    if (!request_success) {
        Serial.println("[ERROR] Fucking request failure! Have retried 3 times!");
        return;
    }

    renderCurrPriceAndChg(display);
}

void StockChart::renderActiveSymbol(Display& display) {
    curr_active_prices_.clear();

    Serial.println(__LINE__);

    bool request_success = false;
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying " + String(i) + " time========");
        if (fetchFullData()) {
            request_success = true;
            break;
        }
        delay(500);
    }

    if (!request_success) {
        Serial.println("[ERROR] Fucking request failure! Have retried 3 times!");
        return;
    }

    Serial.println(__LINE__);
    renderChart(display);

    Serial.println(__LINE__);
    renderSymbol(display);

    Serial.println(__LINE__);
    renderCurrPriceAndChg(display);

    Serial.println(__LINE__);
    renderIndicators(display);
}

void StockChart::renderScreenshot(Display& display) {

    renderChart(display);

    renderSymbol(display);

    renderCurrPriceAndChg(display);

    renderIndicators(display);

    renderArrows(display);
}

void StockChart::prepareScreenshot() {
    http.end();
    client.stop();
}

void StockChart::finishScreenshot() {}

void StockChart::switchSymbol(Display& display, bool left) {
    if (left) {
        curr_active_symbol_ = (curr_active_symbol_ - 1 + symbols_.size()) % symbols_.size();
    } else {
        curr_active_symbol_ = (curr_active_symbol_ + 1) % symbols_.size();
    }
    renderActiveSymbol(display);
}

// Return whether request is sucessful and we get real data
bool StockChart::fetchPriceAndChg() {

    // We decide not implementing incremental update...
    // https://query1.finance.yahoo.com/v8/finance/chart/MSFT?range=1d&interval=1d

    char url[128];
    snprintf(url, sizeof(url),
             "https://query1.finance.yahoo.com/v8/finance/chart/"
             "%s?range=1d&interval=1d",
             symbols_[curr_active_symbol_]);

    http.begin(client, url);
    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");

    // REQUIRED: collect Transfer-Encoding for chunked steam decoding
    // DO NOT REMOVE.
    const char* keys[] = {"Transfer-Encoding"};
    http.collectHeaders(keys, 1);

    int status = http.GET();

    if (status != 200) {
        Serial.println("[ERROR] HTTP error" + String(status));
        error_collection[ErrorType::HttpError].insert(status);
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
    filter["chart"]["result"][0]["meta"]["fulldayPrice"] = true;
    filter["chart"]["result"][0]["meta"]["fulldayChangePercent"] = true;

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response_stream, DeserializationOption::Filter(filter));

    if (error) {
        Serial.println("[ERROR] Json error");
        Serial.println(error.c_str());
        other_json_error.insert(error.c_str());
        printMemInfo();
        client.stop();
        http.end();
        return false;
    }

    float price = doc["chart"]["result"][0]["meta"]["fulldayPrice"];
    float chg = doc["chart"]["result"][0]["meta"]["fulldayChangePercent"];

    curr_active_stock_meta_.price_ = price;
    curr_active_stock_meta_.change_ = chg;
    color_ = (curr_active_stock_meta_.change_ >= 0) ? ST7735_GREEN : ST7735_RED;

    Serial.println(__LINE__);
    Serial.println(String(price));
    Serial.println(String(chg));

    http.end();

    return true;
}

// Return whether request is sucessful and we get real data
bool StockChart::fetchFullData() {

    unsigned long full_test_start = millis();

    // We decide not implementing incremental update...
    char url[128];
    snprintf(url, sizeof(url),
             "https://query1.finance.yahoo.com/v8/finance/chart/"
             "%s?range=1d&interval=1m&indicators=close",
             symbols_[curr_active_symbol_]);

    http.begin(client, url);
    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");

    // REQUIRED: collect Transfer-Encoding for chunked steam decoding
    // DO NOT REMOVE.
    const char* keys[] = {"Transfer-Encoding"};
    http.collectHeaders(keys, 1);

    int status = http.GET();

    if (status != 200) {
        Serial.println("[ERROR] HTTP error" + String(status));
        error_collection[ErrorType::HttpError].insert(status);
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
    filter["chart"]["result"][0]["indicators"]["quote"][0]["close"] = true;
    filter["chart"]["result"][0]["meta"]["fulldayPrice"] = true;
    filter["chart"]["result"][0]["meta"]["fulldayChangePercent"] = true;

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response_stream, DeserializationOption::Filter(filter));

    if (error) {
        Serial.println("[ERROR] Json error");
        Serial.println(error.c_str());
        other_json_error.insert(error.c_str());
        printMemInfo();
        client.stop();
        http.end();
        return false;
    }

    JsonArray prices_json_arrry = doc["chart"]["result"][0]["indicators"]["quote"][0]["close"];
    float price = doc["chart"]["result"][0]["meta"]["fulldayPrice"];
    float chg = doc["chart"]["result"][0]["meta"]["fulldayChangePercent"];


    curr_active_stock_meta_.price_ = price;
    curr_active_stock_meta_.change_ = chg;
    color_ = (curr_active_stock_meta_.change_ >= 0) ? ST7735_GREEN : ST7735_RED;

    if (prices_json_arrry.isNull() || prices_json_arrry.size() == 0) {
        Serial.println("[ERROR] Json is null");
        error_collection[ErrorType::JsonError].insert(0);
        client.stop();
        http.end();
        return false;
    }

    size_t i = 0;
    size_t n = prices_json_arrry.size();
    for (const auto& price : prices_json_arrry) {
        if (i == n - 1) {
            break;
        }
        if (price.isNull()) {
            ++i;
            continue;
        }
        
        curr_active_prices_.push_back(price);
        ++i;
    }

    Serial.println("There are " + String(prices_json_arrry.size()) + " items in JsonArray");
    Serial.println("There are " + String(curr_active_prices_.size()) + " items in curr_active_prices_");

    if (curr_active_prices_.empty()) {
        Serial.println("[ERROR] Godamn yahoo return nothing but shit!");
        client.stop();
        http.end();
        return false;
    }

    unsigned long full_test_end = millis();
    Serial.printf("full_test: %lu ms\n", full_test_end - full_test_start);

    http.end();

    return true;
}

void StockChart::renderChart(Display& display) {

    chart.clearChart(display);

    Serial.println(__LINE__);

    chart.setColor(color_);

    Serial.println(__LINE__);

    chart.render(display);

    Serial.println(__LINE__);
}

void StockChart::renderSymbol(Display& display) {
    // symbol_view.setColor(color_);
    symbol_view.render(display, symbols_[curr_active_symbol_]);
}

void StockChart::renderCurrPriceAndChg(Display& display) {
    float change = curr_active_stock_meta_.change_;

    // price_view.setColor(color_);
    chg_view.setColor(color_);

    price_view.render(display, '$' + String(curr_active_stock_meta_.price_));
    chg_view.render(display, (change > 0 ? "+" : "") + String(change) + '%');
}

void StockChart::renderIndicators(Display& display) {
    int8_t prev_idx = (curr_active_symbol_ - 1 + symbols_.size()) % symbols_.size();
    int8_t next_idx = (curr_active_symbol_ + 1) % symbols_.size();

    left_symbol_indicator.render(display, symbols_[prev_idx]);
    right_symbol_indicator.render(display, symbols_[next_idx]);
}

void StockChart::renderArrows(Display& display) {
    display.getDisplay().fillTriangle(5, 121, 10, 119, 10, 123, ST7735_GRAY);
    display.getDisplay().fillTriangle(155, 121, 150, 119, 150, 123, ST7735_GRAY);
}

void StockChart::printErrorCollection() {
    Serial.println("=================Error Collection=================");
    for (const auto& [error, s] : error_collection) {
        if (error == ErrorType::IpError) {
            Serial.println("Error Type: "
                           "IP_Error: ");
        } else if (error == ErrorType::HttpError) {
            Serial.println("Error Type: "
                           "HTTP_Error: ");
        } else {
            Serial.println("Error Type: "
                           "Json_Error: ");
        }

        for (const auto& v : s) {
            Serial.print(String(v) + ", ");
        }
        Serial.println();
    }
    Serial.println("Other Json Error: ");
    for (const auto& e : other_json_error) {
        Serial.println(e);
    }
}