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
    String symbol_;
    std::vector<float> prices_;
    float price_ = 0.0;
    float change_ = 0.0;
};

class StockChart {
    public:

        StockChart();

        void renderActiveSymbol(Display& display);

        void setSymbols(const std::vector<String>& symbols);

        void switchSymbol(Display& display, bool left);

    private:

        bool makeRequest(StockData& curr_stock);

        void renderSymbol(Display& display);

        void renderCurrPriceAndChg(Display& display);

        void renderChart(Display& display);

        std::vector<StockData> stocks_;

        int8_t curr_active_symbol_ = 0;


};