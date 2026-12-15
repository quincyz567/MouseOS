#pragma once
#include "../drivers/display.h"
#include "../ui/chart_view.hpp"
#include "../ui/text_view.h"
#include "app.h"
#include "app_context.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>
#include <set>
#include <unordered_map>
#include <unordered_set>

struct StockData {
    float price_ = 0.0;
    float change_ = 0.0;
};

// JsonError id: 0: json is null
// 1: other json error

enum class ErrorType {
    IpError,
    HttpError,
    JsonError,
};

class StockChart : public App {
  public:
    StockChart(const std::vector<String>& symbol);

    void start(AppContext& context) override;

    void run(AppContext& context) override;

    void renderActiveSymbol(Display& display);

    void renderActivePriceAndChg(Display& display);

    void switchSymbol(Display& display, bool left);

    // TEST MODULE
    void printErrorCollection();

  private:
    bool fetchPriceAndChg();

    bool fetchFullData();

    void renderSymbol(Display& display);

    void renderCurrPriceAndChg(Display& display);

    void renderChart(Display& display);

    void renderIndicators(Display& display);

  private:
    std::vector<String> symbols_;

    StockData curr_active_stock_meta_;

    std::vector<float> curr_active_prices_;

    int8_t curr_active_symbol_ = 0;

    uint32_t last_min_time = 0;
    uint32_t last_30_time = 0;

    uint16_t color_ = ST7735_ORANGE;

    TextView symbol_view{5, 5, 2, ST7735_WHITE};

    TextView price_view{5, 24, 1, ST7735_WHITE};

    TextView chg_view{120, 24, 1, color_};

    TextView left_symbol_indicator{15, 118, 1, ST7735_GRAY};

    TextView right_symbol_indicator{122, 118, 1, ST7735_GRAY};

    ChartView<float> chart{5, 35, 154, 114, color_, 20, 8, 1};

    NetworkClientSecure client;

    HTTPClient http;

    std::unordered_map<ErrorType, std::unordered_set<int>> error_collection;

    std::set<String> other_json_error;
};