#pragma once
#include <Wire.h>

enum class AccelRange {
    G2 = 0x03,
    G4 = 0x05,
    G8 = 0x08
};

enum class MotionState {
    IDLE,
    POSITIVE_FIRST,
    NEGATIVE_FIRST,
    RECOVERY
};

enum class MotionDirection : uint8_t {
    NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT,
    FORWARD,
    BACKWARD
};

class MotionDriver {

  public:
    MotionDriver();

    void init();

    void update();

    void setRange(AccelRange range);

    float getSensitivity(AccelRange range) const;

    int16_t getX() const { return x_; }
    int16_t getY() const { return y_; }
    int16_t getZ() const { return z_; }

    float getX_A() const { return x_g_ - x_baseline_; }
    float getY_A() const { return y_g_ - y_baseline_; }
    float getZ_A() const { return z_g_ - z_baseline_; }

    bool toUp() const { return direction_ == MotionDirection::UP; }
    bool toDown() const { return direction_ == MotionDirection::DOWN; }

  private:
    uint8_t readRegister(uint8_t reg);

    void readXYZ();

    int16_t decodeAxis(uint8_t low, uint8_t high);




  private:

    static constexpr uint8_t kAccel_SA0 = 36;
    static constexpr uint8_t kAccel_SDA = 33;
    static constexpr uint8_t kAccel_SCL = 21;
    static constexpr uint8_t kAccel_Addr = 0x0F;


    AccelRange range_ = AccelRange::G2;

    static constexpr float alpha = 0.02f;

    int16_t x_ = 0;
    int16_t y_ = 0;
    int16_t z_ = 0;

    float x_g_ = 0.0f;
    float y_g_ = 0.0f;
    float z_g_ = 0.0f;

    float x_baseline_ = 0.0f;
    float y_baseline_ = 0.0f;
    float z_baseline_ = 0.0f;

    bool filterInitialized_ = false;

    MotionState zState_ = MotionState::IDLE;
    uint32_t zStateTime_ = 0;

    MotionDirection direction_ = MotionDirection::NONE;

};