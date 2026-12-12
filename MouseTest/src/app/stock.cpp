#include "stock.h"
#include "../drivers/display.h"
#include "../ui/chart_view.hpp"
#include "../ui/text_view.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>
#include <StreamUtils.h>

StockChart::StockChart() {
    curr_active_prices_.reserve(390);

    client.setInsecure();
    http.useHTTP10(false);
    http.setReuse(true);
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

void StockChart::setSymbols(const std::vector<String>& symbols) {
    symbols_.clear();
    symbols_.reserve(symbols.size());
    for (const auto& symbol : symbols) {
        symbols_.push_back(symbol);
    }
}

void StockChart::renderActiveSymbol(Display& display) {
    curr_active_prices_.clear();

    Serial.println(__LINE__);

    bool request_success = false;
    for (uint8_t i = 0; i < 3; i++) {
        Serial.println("========Trying " + String(i) + " time========");
        if (makeRequest()) {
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
}

void StockChart::switchSymbol(Display& display, bool left) {
    if (left) {
        curr_active_symbol_ = (curr_active_symbol_ + 1) % symbols_.size();
    } else {
        curr_active_symbol_ = (curr_active_symbol_ - 1 + symbols_.size()) % symbols_.size();
    }
    renderActiveSymbol(display);
}

// Return whether request is sucessful and we get real data
bool StockChart::makeRequest() {

    unsigned long full_test_start = millis();

    // We decide not implementing incremental update...
    String url = "https://query1.finance.yahoo.com/v8/finance/chart/";
    url += symbols_[curr_active_symbol_] + "?range=1d&interval=1m&indicators=close";

    http.begin(client, url);
    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");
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
    filter["chart"]["result"][0]["meta"]["regularMarketPrice"] = true;
    filter["chart"]["result"][0]["meta"]["regularMarketChangePercent"] = true;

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
    float price = doc["chart"]["result"][0]["meta"]["regularMarketPrice"];
    float chg = doc["chart"]["result"][0]["meta"]["regularMarketChangePercent"];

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

    for (size_t i = 0; i < prices_json_arrry.size() - 1; ++i) {
        if (prices_json_arrry[i].isNull()) {
            continue;
        }
        curr_active_prices_.push_back(prices_json_arrry[i]);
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

    chart.render(display, curr_active_prices_);

    Serial.println(__LINE__);
}

void StockChart::renderSymbol(Display& display) {
    symbol_view.setText(symbols_[curr_active_symbol_]);
    symbol_view.setColor(color_);
    symbol_view.render(display);
}

void StockChart::renderCurrPriceAndChg(Display& display) {

    price_view.setText(String(curr_active_stock_meta_.price_));
    chg_view.setText(String(curr_active_stock_meta_.change_) + "%");

    price_view.setColor(color_);
    chg_view.setColor(color_);

    price_view.render(display);
    chg_view.render(display);
}
