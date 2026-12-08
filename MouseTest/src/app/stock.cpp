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

void StockChart::renderChart(Display& display, const std::vector<float>& prices) {
    auto color = (change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    ChartView<float, 390> chart(0, 17, color, 10, 1);
    Serial.println(__LINE__);
    chart.render(display, prices);
}

void StockChart::start(Display& display, const String& symbol, bool is_incremental) {
    StockData data = makeRequest(symbol, is_incremental);
    Serial.println(__LINE__);
    if (data.getSuccessful_) {
        Serial.println(__LINE__);
        symbol_ = symbol;
        price_ = data.price_;
        change_ = data.change_;
        renderChart(display, data.prices_);
        renderSymbol(display, symbol);
        renderCurrPriceAndChg(display, data.price_, data.change_);
    }
}

// Return whether request is sucessful and we get real data
StockData StockChart::makeRequest(const String& symbol, bool is_incremental) {

    StockData error_data(false, {}, 0.0, 0.0);

    Serial.println(__LINE__);

    IPAddress ip;
    int result = Network.hostByName("query1.finance.yahoo.com", ip);

    Serial.println(__LINE__);

    if (result != 1) {
        Serial.println("IP error");
        return error_data;
    }

    NetworkClientSecure client;
    client.setInsecure();

    Serial.println(__LINE__);

    HTTPClient http;

    // ?range=1d&interval=1m&indicators=close

    String url = "https://query1.finance.yahoo.com/v8/finance/chart/";
    url += symbol + "?range=1d&";

    Serial.println(__LINE__);

    // Have only implemented not incremental
    if (is_incremental) {
        url += "interval=1d&indicators=close";
    } else {
        url += "interval=1m&indicators=close";
    }
    http.begin(client, url);

    Serial.println(__LINE__);

    http.setUserAgent("MouseOS/1.0");
    http.addHeader("Accept", "application/json");

    http.useHTTP10(true);
    int status = http.GET();

    Serial.println(__LINE__);

    if (status != 200) {
        Serial.println("HTTP error");
        return error_data;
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
        return error_data;
    }

    Serial.println(__LINE__);

    JsonArray prices_json_arrry = doc["chart"]["result"][0]["indicators"]["quote"][0]["close"];
    float price = doc["chart"]["result"][0]["meta"]["regularMarketPrice"];
    float chg = doc["chart"]["result"][0]["meta"]["regularMarketChangePercent"];

    Serial.println(String(price));
    Serial.println(String(chg));

    if (prices_json_arrry.isNull() || prices_json_arrry.size() == 0) {
        Serial.println("Json is null");
        return error_data;
    }

    std::vector<float> prices;
    prices.reserve(390);
    for (size_t i = 0; i < prices_json_arrry.size(); ++i) {
        float price = prices_json_arrry[i];
        if (price == 0) {
            prices.push_back(prices_json_arrry[i - 1]);
        } else {
            prices.push_back(price);
        }
    }

    Serial.println(__LINE__);

    return {true, std::move(prices), price, chg};

}

void StockChart::renderSymbol(Display& display, const String& symbol) {
    display.clearRegion(0, 0, 80, 16);
    auto color = (change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView symbol_view(0, 0, 2, color);
    symbol_view.setText(symbol);
    symbol_view.render(display);
}

void StockChart::renderCurrPriceAndChg(Display& display, float price, float chg) {
    display.clearRegion(60, 0, 90, 16);
    auto color = (change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView price_view(60, 0, 1, color);
    TextView chg_view(60, 9, 1, color);

    price_view.setText(String(price));
    chg_view.setText(String(chg) + "%");

    price_view.render(display);
    chg_view.render(display);
}
