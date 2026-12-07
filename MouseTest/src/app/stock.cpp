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
    ChartView<float, 390> chart(0, 17, color, 2);
    Serial.println(__LINE__);
    chart.render(display, prices);
    
}

void StockChart::start(Display& display, const String& symbol, bool is_incremental) {
    symbol_ = symbol;
    StockData data = makeRequest(symbol, is_incremental);
    Serial.println(__LINE__);
    if (data.getSuccessful_) {
        Serial.println(__LINE__);
        renderChart(display, data.prices_);
        renderSymbol(display, symbol);
        renderCurrPriceAndChg(display, data.price_, data.change_);
    }
}

// Return whether request is sucessful and we get real data
StockData StockChart::makeRequest(const String& symbol, bool is_incremental) {

    StockData data;
    StockData error_data(false, {}, 0.0, 0.0);

    Serial.println(__LINE__);

    IPAddress ip;
    int result = Network.hostByName("query1.finance.yahoo.com", ip);

    Serial.println(__LINE__);

    delay(500);

    if (result == 1) {
        NetworkClientSecure client;
        client.setInsecure();

        Serial.println(__LINE__);

        HTTPClient http;

        String url = "https://query1.finance.yahoo.com/v7/finance/spark?symbols=";
        url += symbol + "&range=1d&";

        Serial.println(__LINE__);

        // Have only implemented not incremental
        if (is_incremental) {
            url += "interval=1d";
        } else {
            url += "interval=1m";
        }
        http.begin(client, url);

        Serial.println(__LINE__);

        http.setUserAgent("MouseOS/1.0");
        http.addHeader("Accept", "application/json");

        http.useHTTP10(true);
        int status = http.GET();

        Serial.println(__LINE__);

        delay(500);

        if (status == 200) {

            JsonDocument filter;
            filter["spark"]["result"][0]["response"][0]["indicators"]["quote"][0]["close"] = true;
            filter["spark"]["result"][0]["response"][0]["meta"]["regularMarketPrice"] = true;
            filter["spark"]["result"][0]["response"][0]["meta"]["regularMarketChangePercent"] = true;

            JsonDocument doc;
            DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));

            Serial.println(__LINE__);

            http.end();
            client.stop();

            if (error) {
                Serial.println("Json error");
                return error_data;
            }

            Serial.println(__LINE__);

            JsonArray prices_json_arrry = doc["spark"]["result"][0]["response"][0]["indicators"]["quote"][0]["close"];
            float price = doc["spark"]["result"][0]["response"][0]["meta"]["regularMarketPrice"];
            float chg = doc["spark"]["result"][0]["response"][0]["meta"]["regularMarketChangePercent"];

            Serial.println(String(price));
            Serial.println(String(chg));

            std::vector<float> prices;
            prices.reserve(390);
            for (const auto& price : prices_json_arrry) {
                prices.push_back(price);
            }

            Serial.println(__LINE__);

            price_ = price;
            change_ = chg;
            data = {true, prices, price, chg};
            return data;

        } else {
            Serial.println("HTTP error");
            return error_data;
        }

    } else {
        Serial.println("IP error");
        return error_data;
    }
}

void StockChart::renderSymbol(Display& display, const String& symbol) {
    display.clearRegion(0, 0, 80, 16);
    auto color = (change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView symbol_view(0, 0, 2, color);
    symbol_view.setText(symbol);
    symbol_view.render(display);
}

void StockChart::renderCurrPriceAndChg(Display& display, float price, float chg) {
    display.clearRegion(100, 0, 159, 16);
    auto color = (change_ >= 0) ? ST7735_GREEN : ST7735_RED;
    TextView price_view(100, 0, 1, color);
    TextView chg_view(100, 9, 1, color);

    price_view.setText(String(price));
    chg_view.setText(String(chg) + "%");

    price_view.render(display);
    chg_view.render(display);
}
