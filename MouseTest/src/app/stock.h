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
#include "../ui/view.h"
#include <Adafruit_GFX.h>

struct StockData {
    float price_ = 0.0;
    float change_ = 0.0;

    void clear() {
        price_ = 0.0;
        change_ = 0.0;
    }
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
    StockChart();

    void start(AppContext& context) override;

    void run(AppContext& context) override;

    void stop(AppContext& context) override;


    void renderActiveSymbol(Display& display);

    void renderActivePriceAndChg(Display& display);

    void switchSymbol(Display& display, bool left);



    void renderScreenshot(Display& display) override ;

    void prepareScreenshot() override;
    
    void finishScreenshot() override;

    

    // TEST MODULE
    void printErrorCollection();

  private:
    bool fetchPriceAndChg();

    bool fetchFullData();

    void renderSymbol(Display& display);

    void renderCurrPriceAndChg(Display& display);

    void renderChart(Display& display);

    void renderIndicators(Display& display);

    void renderArrows(Display& display);

  private:

    static constexpr std::array<const char*, 9> symbols_ = {"QQQM", "MSFT", 
        "NVDA", "MU", "AVGO", "MCD", "NFLX", "GOOG", "AMZN"};

    StockData curr_active_stock_meta_;

    std::vector<float> curr_active_prices_;

    int8_t curr_active_symbol_ = 0;

    uint32_t last_min_time = 0;
    uint32_t last_price_time = 0;

    uint16_t color_ = ST7735_ORANGE;

    TextView symbol_view{5, 2, ST7735_WHITE, bgColor_, View::Alignment::LEFT, 5};

    TextView price_view{24, 1, ST7735_WHITE, bgColor_, View::Alignment::LEFT, 5};

    TextView chg_view{24, 1, color_, bgColor_, View::Alignment::RIGHT, -5};

    TextView left_symbol_indicator{118, 1, ST7735_GRAY, bgColor_, View::Alignment::LEFT, 15};

    TextView right_symbol_indicator{118, 1, ST7735_GRAY, bgColor_, View::Alignment::RIGHT, -15};

    ChartView<float> chart{5, 35, 154, 114, color_, bgColor_, 20, 8, 1, curr_active_prices_};

    NetworkClientSecure client;

    HTTPClient http;

    std::unordered_map<ErrorType, std::unordered_set<int>> error_collection;

    std::set<String> other_json_error;
};