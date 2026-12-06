#include "src/drivers/button.h"
#include "src/drivers/display.h"
#include "src/drivers/joystick.h"
#include "src/ui/chart_view.hpp"
#include "src/ui/text_view.h"
#include "src/utility.hpp"
#include <Arduino.h>
#include <cstdint>

constexpr uint8_t kButtonAPin = 13;
constexpr uint8_t kButtonBPin = 0;
constexpr uint32_t kBaud = 115200;

Display display;
Button buttonA(kButtonAPin);
Button buttonB(kButtonBPin);
Joystick joy;

void setup() {

    String str = "MSFT TO THE MOON";

    display.init();
    buttonA.init();
    buttonB.init();
    joy.init();

    Serial.begin(kBaud);

    TextView header(0, 0, 1, ST7735_GREEN);
    header.setText(str);
    header.render(display);

    std::vector<int> data = {3, 1, 7, 10, 0, 2, 6, 2, 8, 1};

    ChartView<int, 20> chart(0, 10, 159, 127, ST7735_GREEN, 5);
    for (const auto& val : data) {
        chart.renderIncremental(display, val);
        delay(1000);
    }
    
}

void loop() {

    printMemInfo();
    delay(2000);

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

    // joy.update();

    // Serial.print("X: ");
    // Serial.println(joy.get_x_val());

    // Serial.print("Y: ");
    // Serial.println(joy.get_y_val());

    // if (joy.to_left()) Serial.println("To Left");
    // if (joy.to_right()) Serial.println("To Right");
    // if (joy.to_up()) Serial.println("To Up");
    // if (joy.to_down()) Serial.println("To Down");

    // Serial.println("================");
}