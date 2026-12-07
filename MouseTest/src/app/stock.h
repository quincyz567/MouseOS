#pragma once
#include "../drivers/display.h"
#include "../ui/chart_view.hpp"
#include "../ui/text_view.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>


struct StockData {
    bool getSuccessful_ = false;
    std::vector<float> prices_;
    float price_ = 0.0;
    float change_ = 0.0;
};

class StockChart {
    public:

        StockChart();

        void start(Display& display, const String& symbol, bool is_incremental);

    private:

        StockData makeRequest(const String& symbol, bool is_incremental);

        void renderSymbol(Display& display, const String& symbol);

        void renderCurrPriceAndChg(Display& display, float price, float chg);

        void renderChart(Display& display, const std::vector<float>& prices);

        String symbol_;

        float price_ = 1.0;

        float change_ = 0.0;


};