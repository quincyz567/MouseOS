#include <Arduino.h>
#include <cstdint>
#include "utility.h"
#include "display.h"
#include "button.h"
#include "joystick.h"

constexpr int WIDTH = 160;
constexpr int HEIGHT = 128;

#define BUTTON_A_PIN 13
#define BUTTON_B_PIN 0

Display display;
Button buttonA(BUTTON_A_PIN);
Button buttonB(BUTTON_B_PIN);
Joystick joy;

void setup() {
    display.init();
    buttonA.init();
    buttonB.init();
    joy.init();

    Serial.begin(115200);
    display.getDisplay().fillScreen(ST77XX_GREEN);
    
}

void loop() {

    // print_mem_info();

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

    joy.update();

    // Serial.print("X: ");
    // Serial.println(joy.get_x_val());

   

    // Serial.print("Y: ");
    // Serial.println(joy.get_y_val());
     
    
    

    // delay(500);

    if (joy.to_left()) Serial.println("To Left");
    if (joy.to_right()) Serial.println("To Right");
    if (joy.to_up()) Serial.println("To Up");
    if (joy.to_down()) Serial.println("To Down");

    // Serial.println("================");



}