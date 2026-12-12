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
#include <unordered_map>
#include <unordered_set>
#include <set>

struct StockData {
    float price_ = 0.0;
    float change_ = 0.0;
};


// JsonError id: 0: json is null
// 1: other json error

enum ErrorType {
    IpError,
    HttpError,
    JsonError,
};

class StockChart {
  public:
    StockChart();

    void renderActiveSymbol(Display& display);

    void setSymbols(const std::vector<String>& symbols);

    void switchSymbol(Display& display, bool left);

    // TEST MODULE
    void printErrorCollection();

  private:
    bool makeRequest();

    void renderSymbol(Display& display);

    void renderCurrPriceAndChg(Display& display);

    void renderChart(Display& display);

  private:

    std::vector<String> symbols_;

    StockData curr_active_stock_meta_;

    std::vector<float> curr_active_prices_;

    int8_t curr_active_symbol_ = 0;

    uint16_t color_ = ST7735_ORANGE;

    ChartView<float> chart{0, 17, color_, 10, 1};

    TextView symbol_view{0, 0, 2, color_};

    TextView price_view{60, 0, 1, color_};

    TextView chg_view{60, 9, 1, color_};


    NetworkClientSecure client;

    HTTPClient http;

    std::unordered_map<ErrorType, std::unordered_set<int>> error_collection;

    std::set<String> other_json_error;

};