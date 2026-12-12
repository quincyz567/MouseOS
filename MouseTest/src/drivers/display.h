#pragma once
#include <Adafruit_ST7735.h>
#include <SPI.h>

class Display {
  public:
    Display();

    Adafruit_ST7735& getDisplay();

    void init();

    void setBrightness(float brightness);

    float getBrightness() const;

    void switchScreenState();

    void clearRegion(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h);

    uint8_t getWidth() const { return kWidth; }
    uint8_t getHeight() const { return kHeight; }

  private:
    static constexpr uint8_t kCsPin = 17;
    static constexpr uint8_t kDcPin = 7;
    static constexpr uint8_t kRstPin = 17;
    static constexpr uint8_t kMosiPin = 16;
    static constexpr uint8_t kSckPin = 15;
    static constexpr uint8_t kSpiId = 2;
    static constexpr uint8_t kBacklightPin = 41;

    static constexpr uint8_t kWidth = 160;
    static constexpr uint8_t kHeight = 128;

    float brightness_ = 1.0f;

    bool is_screen_off_ = false;

    Adafruit_ST7735 display{&SPI, kCsPin, kDcPin, kRstPin};
};