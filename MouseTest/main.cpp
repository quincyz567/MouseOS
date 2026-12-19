#include "src/app/clock.h"
#include "src/app/stock.h"
#include "src/drivers/button.h"
#include "src/drivers/display.h"
#include "src/drivers/display_driver.h"
#include "src/drivers/joystick.h"
#include "src/drivers/wifi.h"
#include "src/service/time_service.h"
#include "src/ui/chart_view.hpp"
#include "src/ui/text_view.h"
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
#include "src/app/app_manager.h"
#include "src/ui/selection_view.h"


constexpr uint8_t kButtonAPin = 13;
constexpr uint8_t kButtonBPin = 0;
constexpr uint32_t kBaud = 115200;
constexpr uint8_t kMazeBlockSize = 8;

std::vector<String> items_{
    "AAA", "BBB", "CCC",
    "DDD", "EEE", "FFF"
};

DisplayDriver tft_driver;
Display display(tft_driver.getTFT());
Joystick joy;
Button buttonA(kButtonAPin);
Button buttonB(kButtonBPin);
Wifi wifi;

AppContext app_context{
    display,
    joy,
    buttonA,
    buttonB,
    0,
    0};

static bool comboActive = false;


AppManager app_manager(app_context);

SelectionView app_selection(10, 10, 150, 118, true, 9, items_);

StockChart stock_chart;
Clock clock_app;

/*
void allocationFailed(size_t size,
                      uint32_t caps,
                      const char* functionName) {
    esp_rom_printf(
        "\n[ALLOC FAILED] %s: %u bytes, caps=0x%x\n",
        functionName,
        (unsigned int)size,
        (unsigned int)caps
    );
}

void testGetting() {
    int IPFailureCount = 0;
    int HTTPFailureCount = 0;
    int DeserializationFailureCount = 0;
    int ReserveFailureCount = 0;
    int StreamWriteFailure = 0;
    int OtherFailureCount = 0;

    for (int i = 1;; i++) {
        IPAddress ip;
        int result = Network.hostByName("query1.finance.yahoo.com", ip);

        delay(500);

        if (result == 1) {
            NetworkClientSecure client;
            client.setInsecure();

            HTTPClient http;

            http.begin(client,
                       "https://query1.finance.yahoo.com/v7/finance/spark?symbols=MSFT&range=1d&interval=1m");

            http.setUserAgent("MouseOS/1.0");
            http.addHeader("Accept", "application/json");

            http.useHTTP10(true);
            int status = http.GET();

            delay(500);

            if (status == 200) {
                // int expectedSize = http.getSize();

                // StreamString payload;


                // if (!payload.reserve(8500)) {
                //     Serial.println("Reserve failed!");
                //     printMemInfo();

                //     ReserveFailureCount++;
                // }


                // int readResult = http.writeToStream(&payload);

                // Serial.printf("Read result: %d\n", readResult);
                // Serial.printf("Received: %u\n", payload.length());

                // if (readResult == -10) {
                //     Serial.println(http.errorToString(readResult));
                //     StreamWriteFailure++;
                // } else if (readResult < 0) {
                //     Serial.println(http.errorToString(readResult));
                //     OtherFailureCount++;
                // }



                Serial.println("Before streaming and parsing:");
                printMemInfo();

                JsonDocument filter;
                filter["spark"]["result"][0]["response"][0]["indicators"]["quote"][0]["close"] = true;

                JsonDocument doc;
                DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));
                // DeserializationError error = deserializeJson(doc, payload.c_str(), DeserializationOption::Filter(filter));
                // DeserializationError error = deserializeJson(doc, payload.c_str());

                if (error) {
                    DeserializationFailureCount++;

                    Serial.println("\n=== Deserialization Failure ===");

                    Serial.println(error.c_str());
                    // Serial.printf("Expected: %d\n", expectedSize);
                    // Serial.printf("Received: %u\n", http.get);
                    // Serial.println(payload);
                    printMemInfo();

                    Serial.println("=== End of Failure Report ===\n");

                }

                JsonArray prices = doc["spark"]["result"][0]["response"][0]["indicators"]["quote"][0]["close"];


                Serial.println("After streaming and parsing:");
                printMemInfo();

                http.end();
                client.stop();

            } else {
                Serial.printf("HTTP GET result: %d\n", status);
                HTTPFailureCount++;

            }

        } else {
            Serial.printf("DNS result: %d\n", result);
            Serial.println(ip);
            IPFailureCount++;
        }

        Serial.println("Number of requests made: ");
        Serial.println(String(i));
        Serial.println("Number of IP failure: ");
        Serial.println(String(IPFailureCount));
        Serial.println("Number of HTTP failure: ");
        Serial.println(String(HTTPFailureCount));
        Serial.println("Number of Desirialization failure: ");
        Serial.println(String(DeserializationFailureCount));
        Serial.println("Number of SteamWrite failure: ");
        Serial.println(String(StreamWriteFailure));
        Serial.println("Number of Other failure: ");
        Serial.println(String(OtherFailureCount));

    }
}

*/

void setup() {

    Serial.begin(kBaud);

    waitForDebugger(false);

    Serial.println("========== MouseOS Booting ==========");

    wifi.init();
    tft_driver.init();
    buttonA.init();
    buttonB.init();
    joy.init();

    uint32_t start = millis();

    while (!wifi.isConnected()) {
        if (millis() - start >= 10000) {
            Serial.println("WiFi connection timeout");
            return;
        }

        delay(10);
    }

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

    printMemInfo();

    Serial.println(__LINE__);

    display.getDisplay().fillScreen(BIOS_BLUE);

    app_manager.startApp(clock_app, app_context);
    // app_manager.startApp(stock_chart, app_context);
    

    app_selection.render(display);

    Serial.println(__LINE__);

    // display.getDisplay().fillScreen(0xedeb);

    // for (uint8_t i = 0; i < display.getHeight(); i += kMazeBlockSize) {
    //     display.getDisplay().drawFastHLine(0, i, display.getWidth(), 0x838A);
    // }

    // for (uint8_t i = 0; i < display.getWidth(); i += kMazeBlockSize) {
    //     display.getDisplay().drawFastVLine(i, 0, display.getHeight(), 0x838A);
    // }
}

void loop() {

    app_context.update();

    app_manager.run(app_context);

    // stock_chart.run(app_context);
    // clock_app.run(app_context);

    if (buttonA.justReleased()) {
        app_manager.screenshot();
    }

    if (joy.toDown()) {
        app_selection.moveDown(display);
    } else if (joy.toUp()) {
        app_selection.moveUp(display);
    }





    // Serial.println(__LINE__);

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

    // Serial.println(__LINE__);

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