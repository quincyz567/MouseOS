#pragma once
#include "../ui/text_view.h"
#include "../ui/view.h"
#include "../utility.h"
#include "app.h"
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>

struct Flight {
    uint32_t hex;
    char flight[10];
    char type[10];
    uint16_t gs;
    float track;
    uint16_t alt;
    float dst; // r
    float dir; // theta

    void clear() {
        *this = Flight{};
    }
};

struct Route {
    char origin[5];
    char dest[5];
    void clear() {
        *this = Route{};
    }
};

class FlightRadar : public App {
  public:
    FlightRadar(AppContext& context);

    void start() override;
    void run() override;
    void stop() override;

    void prepareScreenshot() override;

    void renderScreenshot(Display& display) override;

  private:
    void switchActiveFlight(bool left);

    void updateIdx();

    bool requstBasicInfo();

    bool fetchBasicInfo();

    void renderPlane(Display& display, const Flight& flight, uint16_t color);

    void renderAllPlanes(Display& display);

    void renderSideInfo(Display& display);

    void renderGraph(Display& display);

    void renderRect(Display& display, uint16_t color, uint16_t x1, uint16_t y1,
                    uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3);

  private:
    NetworkClientSecure client;
    HTTPClient http;

  private:
    TextView flight_sign_{0, 1, FLIGHT_YELLOE, View::Alignment::LEFT, 0};
    TextView range_view_{121, 1, FLIGHT_CYAN, View::Alignment::LEFT, 0};
    TextView obs_pt_view_{90, 121, 1, FLIGHT_CYAN};

    TextView type_view_{126, 25, 1, FLIGHT_WHITE};
    TextView ori_view_{126, 45, 1, FLIGHT_CYAN};
    TextView dest_view_{126, 65, 1, FLIGHT_CYAN};
    TextView gs_view_{126, 85, 1, FLIGHT_GREEN};
    TextView alt_view_{126, 105, 1, FLIGHT_GREEN};

    static constexpr int16_t box_padding_ = 2;

    static constexpr uint16_t circle_radius_ = 55;
    static constexpr float plane_circle_radius_ = 3.0f;

  private:
    // latitude and longitute of observation point
    static constexpr float obs_lat_ = 40.06;
    static constexpr float obs_lon_ = -88.14;

    // Shenzhen
    // static constexpr float obs_lat_ = 37.64;
    // static constexpr float obs_lon_ = -120.99;

    std::vector<Flight> flights_;

    uint32_t active_hex_ = 0;
    size_t active_idx_ = 0;
    Route active_route_;

    uint16_t range_ = 30;

    uint32_t last_update_time_ = 0;

    // Maximum number of flight in the range without
    // resizing vector
    static constexpr size_t size_ = 20;
};