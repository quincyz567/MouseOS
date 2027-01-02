#pragma once
#include "../drivers/mouse_tls_client.h"
#include "../ui/selection_view.h"
#include "../ui/text_view.h"
#include "../ui/view.h"
#include "../utility.h"
#include "app.h"
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>

struct Flight {
    uint32_t hex;
    char flight[9];
    char type[7];
    uint16_t gs;
    float track;
    uint16_t alt;
    float dst; // r
    float dir; // theta
    float lat;
    float lon;

    void clear() {
        *this = Flight{};
    }
};

struct Route {
    char flight[9];
    char origin[5] = "----";
    char dest[5] = "----";

    void clear() {
        *this = Route{};
    }
};

enum class Page : uint8_t {
    Radar,
    Settings
};

class FlightRadar : public App {
  public:
    FlightRadar(AppContext& context);

    void start() override;
    void run() override;
    void stop() override;

    void prepareScreenshot() override;

    void render(Display& display) override;

  private:
    void switchActiveFlight(bool left);

    void updateIdx();

    bool requstBasicInfo();
    bool fetchBasicInfo();

    bool requestRouteInfo();
    bool fetchRouteInfo();

    void renderPlane(Display& display, const Flight& flight, uint16_t color);

    void renderAllPlanes(Display& display);

    void renderSideInfo(Display& display);

    void renderGraph(Display& display);

    void renderRect(Display& display, uint16_t color, uint16_t x1, uint16_t y1,
                    uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3);


  private:
    // adsb.fi — HTTPS
    HTTPClient http;

    // adsb.im — HTTP
    NetworkClient route_client;
    HTTPClient route_http;

  private:
    size_t hash(const char* flight);

    Route* find(const char* flight);

    void insert(const Route& r);

  private:
    TextView flight_sign_{0, 1, FLIGHT_YELLOE, View::Alignment::LEFT, 0};
    TextView range_view_{121, 1, FLIGHT_CYAN, View::Alignment::LEFT, 0};
    TextView obs_pt_view_{90, 121, 1, FLIGHT_CYAN};
    TextView flight_num_view_{112, 1, FLIGHT_CYAN, View::Alignment::LEFT, 0};

    TextView type_view_{126, 25, 1, FLIGHT_WHITE};
    TextView ori_view_{126, 45, 1, FLIGHT_CYAN};
    TextView dest_view_{126, 65, 1, FLIGHT_CYAN};
    TextView gs_view_{126, 85, 1, FLIGHT_GREEN};
    TextView alt_view_{126, 105, 1, FLIGHT_GREEN};
    TextView alt_view_tag_{126, 115, 1, FLIGHT_GREEN};

    static constexpr int16_t box_padding_ = 2;

    // In pixel
    static constexpr uint16_t circle_radius_ = 55;
    static constexpr float plane_circle_radius_ = 9.0f;

  private:
    // latitude and longitute of observation point

    // Champaign
    // static constexpr float obs_lat_ = 40.06;
    // static constexpr float obs_lon_ = -88.14;

    // Shunde
    static constexpr float obs_lat_ = 22.78;
    static constexpr float obs_lon_ = 113.34;

    char* location_[5];

    // HKG
    // static constexpr float obs_lat_ = 22.31;
    // static constexpr float obs_lon_ = 113.92;

    // Shenzhen
    // static constexpr float obs_lat_ = 37.64;
    // static constexpr float obs_lon_ = -120.99;

    static constexpr size_t cache_size_ = 128;
    std::vector<Flight> flights_;
    Route cache_routes_[cache_size_] = {};

    uint32_t active_hex_ = 0;
    size_t active_idx_ = 0;

    uint16_t range_ = 30;

    uint32_t last_update_time_ = 0;
    uint32_t last_cache_time_ = 0;

    uint32_t update_inverval_ = 5000;
    static constexpr uint32_t cache_interval = 32000;

    // Maximum number of flight in the range without
    // resizing vector
    static constexpr size_t size_ = 40;

  private:
    TextView setting_title_{5, 5, 2, FLIGHT_WHITE};

    Page page_ = Page::Radar;

    
    std::array<char[20], 3> settings_text_{};

    inline static constexpr const char* range_options_[5] = {"10", "15", "20", "25", "30"};
    inline static constexpr const char* location_options[4] = {"HOME", "ZGGG", "VHHH", "KORD"};
    inline static constexpr const char* interval_options[3] = {"5s", "8s", "10s"};

    inline static constexpr const uint16_t ranges_[] = {10, 15, 20, 25, 30};
    inline static constexpr const uint16_t interval_[] = {5, 8, 10};

    SelectionView<std::array<char[20], 3>> setting_selection_view_{20, 20, 150, 120,
                                                                   false, ST7735_BLACK, FLIGHT_GREEN,
                                                                   5, settings_text_};
};