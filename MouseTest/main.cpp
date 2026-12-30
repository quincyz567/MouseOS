#include "src/app/app_manager.h"
#include "src/app/clock.h"
#include "src/app/menu.h"
#include "src/app/simple_controller.h"
#include "src/app/flight_radar.h"
#include "src/app/stock.h"
#include "src/drivers/button.h"
#include "src/drivers/display.h"
#include "src/drivers/display_driver.h"
#include "src/drivers/joystick.h"
#include "src/drivers/motion_driver.h"
#include "src/drivers/wifi.h"
#include "src/service/power_service.h"
#include "src/service/time_service.h"
#include "src/ui/chart_view.hpp"
#include "src/ui/text_view.h"
#include "src/ui/widgets/battery_widget.hpp"
#include "src/ui/widgets/clock_widget.hpp"
#include "src/utility.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <Network.h>
#include <NetworkClient.h>
#include <NetworkClientSecure.h>
#include <StreamString.h>
#include <cstdint>
#include <esp_heap_caps.h>
#include <esp_rom_sys.h>
#include <time.h>
#include "esp_system.h"
#include "src/ui/widgets/network_widget.hpp"
#include "esp_heap_caps.h"

volatile size_t failed_size = 0;
volatile uint32_t failed_caps = 0;
const char* volatile failed_func = nullptr;


static void onAllocFailed(size_t size, uint32_t caps,
                          const char* function_name) {
    failed_size = size;
    failed_caps = caps;
    failed_func = function_name;
}


constexpr uint8_t kButtonAPin = 13;
constexpr uint8_t kButtonBPin = 0;
constexpr uint32_t kBaud = 115200;
constexpr uint8_t kMazeBlockSize = 8;

DisplayDriver tft_driver;
Display display(tft_driver.getTFT());
Joystick joy;
MotionDriver motion;
Button buttonA(kButtonAPin);
Button buttonB(kButtonBPin);
Wifi wifi;

AppContext app_context_{
    display,
    joy,
    motion,
    buttonA,
    buttonB,
    wifi,
    0,
    0};

static bool comboActive = false;
static bool buttonLock = false;

StockChart stock_chart_(app_context_);
SimpleController simple_controller_(app_context_);
FlightRadar flight_radar_(app_context_);

// Widgets
ClockWidget clock_widget_;
BatteryWidget battery_widget_;
NetworkWidget network_widget_;


Menu menu_({&stock_chart_, &simple_controller_, &flight_radar_}, app_context_);

AppManager app_manager_(app_context_, menu_, {&clock_widget_, &battery_widget_, &network_widget_});

uint32_t last_time_print_heap_chunk_info = 0;


void setup() {

    simple_controller_.initUSB();

    Serial.begin(kBaud);

    waitForDebugger(false);

    Serial.println("========== MouseOS Booting ==========");

    uint32_t start = millis();

    wifi.init();
    tft_driver.init();
    buttonA.init();
    buttonB.init();
    joy.init();
    motion.init();
    motion.setRange(AccelRange::G4);

    

    while (!wifi.isConnected()) {
        if (millis() - start >= 10000) {
            Serial.println("WiFi connection timeout");
            return;
        }

        delay(10);
    }

    heap_caps_register_failed_alloc_callback(onAllocFailed);

    network_widget_.updateWidget(app_context_);

    Serial.printf("WiFi connected in %lu ms\n",
                  millis() - start);

    Serial.printf("WiFi status: %d\n", WiFi.status());
    Serial.println(WiFi.localIP());
    Serial.println(WiFi.dnsIP());

    IPAddress ip;
    int result = Network.hostByName(
        "query1.finance.yahoo.com", ip);

    Serial.printf("DNS result: %d\n", result);
    Serial.println(ip);

    syncTime();
    setup_power();


    Serial.printf("Reset reason: %d\n", esp_reset_reason());



    // display.getDisplay().fillScreen(BIOS_BLUE);

    // display.getDisplay().fillScreen(0xedeb);

    // for (uint8_t i = 0; i < display.getHeight(); i += kMazeBlockSize) {
    //     display.getDisplay().drawFastHLine(0, i, display.getWidth(), 0x838A);
    // }

    // for (uint8_t i = 0; i < display.getWidth(); i += kMazeBlockSize) {
    //     display.getDisplay().drawFastVLine(i, 0, display.getHeight(), 0x838A);
    // }

    //============================================================

    app_manager_.startApp(menu_);
}

void loop() {

    // Should be moved to task manager (TODO)
    wifi.run();

    // Serial.println(app_manager_.getActiveAppName());

    app_context_.update();

    // if (app_context_.uptime - last_time_print_heap_chunk_info > 1000) {
    //     printMemInfo();
    //     last_time_print_heap_chunk_info = app_context_.uptime;
    // }

    

    app_manager_.run();

    // Start the app we want
    if (app_manager_.in_menu() && app_context_.buttonA.justReleased() && !comboActive && !buttonLock) {

        App* selectedApp = menu_.getSelectedApp();
        if (selectedApp != nullptr) {
            if (selectedApp->requireButtonLock()) {
                buttonLock = true;
            }
            app_manager_.startApp(*selectedApp);
        }

    } else if (!app_manager_.in_menu() && app_context_.buttonB.justReleased() && !comboActive && !buttonLock) {
        app_manager_.startApp(menu_);
    }

    if (buttonA.isPressed() && buttonB.isPressed() && !comboActive && !buttonLock) {
        comboActive = true;
        app_manager_.screenshot();
    }
    if (!buttonA.isPressed() && !buttonB.isPressed() && comboActive && !buttonLock) {
        comboActive = false;
    }
    if (joy.isRight() && buttonA.isPressed() && buttonB.isPressed() && buttonLock) {
        buttonLock = false;
        comboActive = true;
    }

    // Serial.printf("X: %d \t Y: %d \t Z: %d \n", motion.getX(), motion.getY(), motion.getZ());
    // static uint32_t lastPrint = 0;

    // if (millis() - lastPrint >= 10) {
    //     lastPrint = millis();

    //     Serial.printf(">X:%f,Y:%f,Z:%f\r\n",
    //                   motion.getX_A(),
    //                   motion.getY_A(),
    //                   motion.getZ_A());
    // }

    // ===========================================================


    // if (buttonA.justReleased()) {
    //     stock_chart.printErrorCollection();
    // }

    // Works fine, brightness adjectment, temp comment out
    // if (buttonA.justReleased() && !comboActive)
    //     tft_driver.setBrightness(tft_driver.getBrightness() + 0.25f);
    // if (buttonB.justReleased() && !comboActive)
    //     tft_driver.setBrightness(tft_driver.getBrightness() - 0.25f);
    // if (buttonA.isPressed() && buttonB.isPressed() && !comboActive) {
    //     comboActive = true;
    //     tft_driver.switchScreenState();
    // }
    // if (!buttonA.isPressed() && !buttonB.isPressed() && comboActive) {
    //     comboActive = false;
    // }


    /*
    buttonA.update();
    buttonB.update();


    if (buttonA.justPressed()) {
        display.setBrightness(1);
        display.getDisplay().fillScreen(ST77XX_GREEN);
        Serial.println("Button A is just pressed");
    }
    if (buttonA.justReleased()) {
        display.setBrightness(0);
        Serial.println("Button A is just released");
    }
    if (buttonA.isPressed()) {
        Serial.println("Button A is pressed now...");
    }

    if (buttonB.justPressed()) {
        display.setBrightness(1);
        display.getDisplay().fillScreen(ST77XX_RED);
        Serial.println("Button B is just pressed");
    }
    if (buttonB.justReleased()) {
        display.setBrightness(0);
        Serial.println("Button B is just released");
    }
    if (buttonB.isPressed()) {
        Serial.println("Button B is pressed now...");
    }
    */

    /* joy.update();

    // Serial.print("X: ");
    // Serial.println(joy.get_x_val());

    // Serial.print("Y: ");
    // Serial.println(joy.get_y_val());

    // if (joy.to_left()) Serial.println("To Left");
    // if (joy.to_right()) Serial.println("To Right");
    // if (joy.to_up()) Serial.println("To Up");
    // if (joy.to_down()) Serial.println("To Down");

     Serial.println("================");
    */
}