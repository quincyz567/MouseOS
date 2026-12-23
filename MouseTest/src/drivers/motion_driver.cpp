#include "motion_driver.h"
#include <Arduino.h>

MotionDriver::MotionDriver() {}

void MotionDriver::init() {
    pinMode(kAccel_SA0, OUTPUT);
    digitalWrite(kAccel_SA0, LOW);

    Wire.begin(kAccel_SDA, kAccel_SCL, 400000);

    uint8_t chipID = readRegister(0x00);
    Serial.printf("STK Chip ID: 0x%02X\n", chipID);
}

void MotionDriver::update() {

    direction_ = MotionDirection::NONE;

    readXYZ();


    constexpr float threshold = 1.5f;
    constexpr float idle_threshold = 0.8f;
    constexpr uint16_t timeout = 200;
    constexpr uint16_t recovery_time = 300;

    float z_a = getZ_A();
    const uint32_t now = millis();

    switch (zState_) {
        case MotionState::IDLE:
            if (z_a > threshold) {
                zState_ = MotionState::POSITIVE_FIRST;
                zStateTime_ = now;
            } else if (z_a < -threshold) {
                zState_ = MotionState::NEGATIVE_FIRST;
                zStateTime_ = now;
            }
            break;
        
        case MotionState::POSITIVE_FIRST:
            if (now - zStateTime_ > timeout) {
                zState_ = MotionState::RECOVERY;
                zStateTime_ = now;
            } else if (z_a < -threshold){
                direction_ = MotionDirection::DOWN;
                zState_ = MotionState::RECOVERY;
                zStateTime_ = now;
            }
            break;

        case MotionState::NEGATIVE_FIRST:
            if (now - zStateTime_ > timeout) {
                zState_ = MotionState::RECOVERY;
                zStateTime_ = now;
            } else if (z_a > threshold){
                direction_ = MotionDirection::UP;
                zState_ = MotionState::RECOVERY;
                zStateTime_ = now;
            }
            break;

        case MotionState::RECOVERY:
            if (now - zStateTime_ > recovery_time && fabsf(z_a) < idle_threshold) {
                zState_ = MotionState::IDLE;
            }
            break;
    }
}

void MotionDriver::setRange(AccelRange range) {
    Wire.beginTransmission(kAccel_Addr);
    Wire.write(0x0F);
    Wire.write(static_cast<uint8_t>(range));

    if (Wire.endTransmission() == 0) {
        range_ = range;
    }
}

float MotionDriver::getSensitivity(AccelRange range) const {
    switch (range) {
    case AccelRange::G2:
        return 1024.0f;

    case AccelRange::G4:
        return 512.0f;

    case AccelRange::G8:
        return 256.0f;
    }
    return 1024.0f;
}

uint8_t MotionDriver::readRegister(uint8_t reg) {
    Wire.beginTransmission(kAccel_Addr);
    Wire.write(reg);

    Wire.endTransmission(false);

    Wire.requestFrom(kAccel_Addr, 1);

    return Wire.read();
}

void MotionDriver::readXYZ() {
    Wire.beginTransmission(kAccel_Addr);
    Wire.write(0x02);

    if (Wire.endTransmission(false) != 0)
        return;

    if (Wire.requestFrom(kAccel_Addr, 6) != 6)
        return;

    uint8_t data[6];
    for (uint8_t i = 0; i < 0x06; ++i) {
        data[i] = Wire.read();
    }

    x_ = decodeAxis(data[0], data[1]);
    y_ = decodeAxis(data[2], data[3]);
    z_ = decodeAxis(data[4], data[5]);

    float sensitivity = getSensitivity(range_);

    x_g_ = x_ / sensitivity;
    y_g_ = y_ / sensitivity;
    z_g_ = z_ / sensitivity;

    if (!filterInitialized_) {
        x_baseline_ = x_g_;
        y_baseline_ = y_g_;
        z_baseline_ = z_g_;

        filterInitialized_ = true;
        return;
    }

    x_baseline_ += alpha * (x_g_ - x_baseline_);
    y_baseline_ += alpha * (y_g_ - y_baseline_);
    z_baseline_ += alpha * (z_g_ - z_baseline_);
}

int16_t MotionDriver::decodeAxis(uint8_t low, uint8_t high) {
    uint16_t raw = (uint16_t(high) << 4) | (low >> 4);
    if (raw & 0x800) {
        raw |= 0xF000;
    }
    return static_cast<int16_t>(raw);
}
