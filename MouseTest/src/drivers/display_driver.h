#pragma once
#include <Adafruit_ST7735.h>
#include <SPI.h>

class DisplayDriver {
  public:
    DisplayDriver() = default;

    Adafruit_ST7735& getTFT();

    void init();

    void setBrightness(float brightness);

    float getBrightness() const;

    void switchScreenState();

    uint8_t getWidth() const { return tft_.width(); }
    uint8_t getHeight() const { return tft_.height(); }


  private:
    static constexpr uint8_t kCsPin = 17;
    static constexpr uint8_t kDcPin = 7;
    static constexpr uint8_t kRstPin = 18;
    static constexpr uint8_t kMosiPin = 16;
    static constexpr uint8_t kSckPin = 15;
    static constexpr uint8_t kSpiId = 2;
    static constexpr uint8_t kBacklightPin = 41;

    float brightness_ = 1.0f;

    bool is_screen_off_ = false;

    Adafruit_ST7735 tft_{&SPI, kCsPin, kDcPin, kRstPin};
};