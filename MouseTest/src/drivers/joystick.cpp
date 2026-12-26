#include "joystick.h"
#include <algorithm>
#include <cmath>
#include <esp32-hal-gpio.h>
#include <Arduino.h>

Joystick::Joystick(float continuous_dz, float directional_dz) : continuous_dz_(continuous_dz),
                                                                directional_dz_(directional_dz) {}

void Joystick::init() {
    pinMode(JOYSTICK_X_PIN, INPUT);
    pinMode(JOYSTICK_Y_PIN, INPUT);
    analogReadResolution(12);

    update();

    x_prev_dir_state_ = x_curr_dir_state_;
    y_prev_dir_state_ = y_curr_dir_state_;
}

void Joystick::update() {
    int x_raw = analogRead(JOYSTICK_X_PIN);
    int y_raw = analogRead(JOYSTICK_Y_PIN);

    x_val_ = std::clamp((x_raw <= X_CEN
                             ? 1.0f * (X_CEN - x_raw) / (X_CEN - X_MIN)
                             : 1.0f * (X_CEN - x_raw) / (X_MAX - X_CEN)),
                        -1.0f, 1.0f);

    y_val_ = std::clamp((y_raw <= Y_CEN
                             ? 1.0f * (Y_CEN - y_raw) / (Y_CEN - Y_MIN)
                             : 1.0f * (Y_CEN - y_raw) / (Y_MAX - Y_CEN)),
                        -1.0f, 1.0f);

    x_val_ = (std::abs(x_val_) < continuous_dz_) ? 0.0f : x_val_;
    y_val_ = (std::abs(y_val_) < continuous_dz_) ? 0.0f : y_val_;

    x_prev_dir_state_ = x_curr_dir_state_;
    y_prev_dir_state_ = y_curr_dir_state_;

    if (x_val_ < -directional_dz_) {
        x_curr_dir_state_ = -1;
    } else if (x_val_ > directional_dz_) {
        x_curr_dir_state_ = 1;
    } else {
        x_curr_dir_state_ = 0;
    }

    if (y_val_ < -directional_dz_) {
        y_curr_dir_state_ = -1;
    } else if (y_val_ > directional_dz_) {
        y_curr_dir_state_ = 1;
    } else {
        y_curr_dir_state_ = 0;
    }
}

float Joystick::getX() const { return x_val_; }

float Joystick::getY() const { return y_val_; }

int8_t Joystick::getX_INT8() const {
    return x_val_ * 127;
}

int8_t Joystick::getY_INT8() const {
    return y_val_ * 127;
}

bool Joystick::toLeft() const {
    if (x_prev_dir_state_ == 0 && x_curr_dir_state_ == -1) {
        Serial.println("JOYSTICK TO LEFT");
        return true;
    }
    return false;
}

bool Joystick::toRight() const {
    if (x_prev_dir_state_ == 0 && x_curr_dir_state_ == 1) {
        Serial.println("JOYSTICK TO RIGHT");
        return true;
    }
    return false;
    
}

bool Joystick::toUp() const {
    if (y_prev_dir_state_ == 0 && y_curr_dir_state_ == 1) {
        Serial.println("JOYSTICK TO UP");
        return true;
    }
    return false;
}

bool Joystick::toDown() const {
    if (y_prev_dir_state_ == 0 && y_curr_dir_state_ == -1) {
        Serial.println("JOYSTICK TO DOWN");
        return true;
    }
    return false;
}

bool Joystick::isLeft() const {
    return x_curr_dir_state_ == -1;
}

bool Joystick::isRight() const {
    return x_curr_dir_state_ == 1;
}

bool Joystick::isUp() const {
    return y_curr_dir_state_ == 1;
}

bool Joystick::isDown() const {
    return y_curr_dir_state_ == -1;
}

bool Joystick::isLeftReleased() const {
    return x_prev_dir_state_ == -1 && x_curr_dir_state_ == 0;
}

bool Joystick::isRightReleased() const {
    return x_prev_dir_state_ == 1 && x_curr_dir_state_ == 0;
}

bool Joystick::isUpReleased() const {
    return y_prev_dir_state_ == 1 && x_curr_dir_state_ == 0;
}

bool Joystick::isDownReleased() const {
    return y_prev_dir_state_ == -1 && x_curr_dir_state_ == 0;
}