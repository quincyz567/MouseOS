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

StockChart::StockChart() {}

void StockChart::setSymbols(const std::vector<String>& symbols) {
    stocks_.clear();
    stocks_.reserve(symbols.size());
    for (const auto& symbol : symbols) {
        stocks_.push_back({symbol, {}, 0.0, 0.0});
        stocks_.back().prices_.reserve(390);
    }
}

void StockChart::renderActiveSymbol(Display& display) {
    stocks_[curr_active_symbol_].prices_.clear();
    bool request_result = makeRequest(stocks_[curr_active_symbol_]);
    Serial.println(__LINE__);
    if (request_result) {
        Serial.println(__LINE__);
        renderChart(display);
        renderSymbol(display);
        renderCurrPriceAndChg(display);
    }
}

void StockChart::switchSymbol(Display& display, bool left) {
    if (left) {
        curr_active_symbol_ = (curr_active_symbol_ + 1) % stocks_.size();
    } else {
        curr_active_symbol_ = (curr_active_symbol_ - 1 + stocks_.size()) % stocks_.size();
    }
    renderActiveSymbol(display);
}


// Return whether request is sucessful and we get real data
bool StockChart::makeRequest(StockData& curr_stock) {

    // StockData error_data("", {}, 0.0, 0.0);

    Serial.println(__LINE__);

    IPAddress ip;
    int result = Network.hostByName("query1.finance.yahoo.com", ip);

    Serial.println(__LINE__);

    if (result != 1) {
        Serial.println("IP error");
        return false;
    }

    NetworkClientSecure client;
    client.setInsecure();

    Serial.println(__LINE__);

    HTTPClient http;


    // We decide not implementing incremental update...
    String url = "https://query1.finance.yahoo.com/v8/finance/chart/";
    url += curr_stock.symbol_ + "?range=1d&interval=1m&indicators=close";

    Serial.println(__LINE__);


    http.begin(client, url);

    Serial.println(__LINE__);

    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");

    http.useHTTP10(true);
    int status = http.GET();

    Serial.println(__LINE__);

    if (status != 200) {
        Serial.println("HTTP error");
        return false;
    }

    JsonDocument filter;
    filter["chart"]["result"][0]["indicators"]["quote"][0]["close"] = true;
    filter["chart"]["result"][0]["meta"]["regularMarketPrice"] = true;
    filter["chart"]["result"][0]["meta"]["regularMarketChangePercent"] = true;

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));

    Serial.println(__LINE__);

    http.end();
    client.stop();

    if (error) {
        Serial.println("Json error");
        Serial.println(error.c_str());
        return false;
    }

    Serial.println(__LINE__);

    JsonArray prices_json_arrry = doc["chart"]["result"][0]["indicators"]["quote"][0]["close"];
    float price = doc["chart"]["result"][0]["meta"]["regularMarketPrice"];
    float chg = doc["chart"]["result"][0]["meta"]["regularMarketChangePercent"];

    Serial.println(String(price));
    Serial.println(String(chg));
    curr_stock.price_ = price;
    curr_stock.change_ = chg;

    if (prices_json_arrry.isNull() || prices_json_arrry.size() == 0) {
        Serial.println("Json is null");
        return false;
    }

    // std::vector<float> prices;
    // prices.reserve(390);

    auto& curr_symbol_prices = curr_stock.prices_;

    for (size_t i = 0; i < prices_json_arrry.size(); ++i) {
        float price = prices_json_arrry[i];
        if (price == 0) {
            curr_symbol_prices.push_back(prices_json_arrry[i - 1]);
        } else {
            curr_symbol_prices.push_back(price);
        }
    }

    Serial.println(__LINE__);

    return true;

}

void StockChart::renderChart(Display& display) {
    auto color = (stocks_[curr_active_symbol_].change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    ChartView<float, 390> chart(0, 17, color, 10, 1);
    Serial.println(__LINE__);
    chart.clearChart(display);
    chart.render(display, stocks_[curr_active_symbol_].prices_);
}

void StockChart::renderSymbol(Display& display) {
    display.clearRegion(0, 0, 80, 16);
    auto color = (stocks_[curr_active_symbol_].change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView symbol_view(0, 0, 2, color, ST7735_BLACK);
    symbol_view.setText(stocks_[curr_active_symbol_].symbol_);
    symbol_view.render(display);
}

void StockChart::renderCurrPriceAndChg(Display& display) {
    display.clearRegion(60, 0, 110, 16);
    auto color = (stocks_[curr_active_symbol_].change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView price_view(60, 0, 1, color, ST7735_BLACK);
    TextView chg_view(60, 9, 1, color, ST7735_BLACK);

    price_view.setText(String(stocks_[curr_active_symbol_].price_));
    chg_view.setText(String(stocks_[curr_active_symbol_].change_) + "%");

    price_view.render(display);
    chg_view.render(display);
}
