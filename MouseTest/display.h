#pragma once
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define CS_pin 17
#define DC_pin 7
#define RST_pin 17
#define MOSI_pin 16
#define SCLK_pin 15
#define SPI_id 2
#define SCK_pin 15
#define backlight_pin 41

class Display {
  public:
    Display();

    Adafruit_ST7735& getDisplay();

    void init();

    void setBrightness(double brightness);


  private:

    Adafruit_ST7735 display{&SPI, CS_pin, DC_pin, RST_pin};


};