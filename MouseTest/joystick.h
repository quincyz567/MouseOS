#pragma once
#include <cstdint>

class Joystick {

  public:
    Joystick(float continuous_dz = 0.03f, float directional_dz = 0.5f);

    void init();

    void update();

    float get_x_val() const;

    float get_y_val() const;

    bool to_left() const;

    bool to_right() const;

    bool to_up() const;

    bool to_down() const;

  private:

    static constexpr uint8_t JOYSTICK_X_PIN = 5;
    static constexpr uint8_t JOYSTICK_Y_PIN = 4;

    static constexpr uint16_t X_MIN = 300;
    static constexpr uint16_t X_CEN = 1208;
    static constexpr uint16_t X_MAX = 2100;

    static constexpr uint16_t Y_MIN = 286;
    static constexpr uint16_t Y_CEN = 1187;
    static constexpr uint16_t Y_MAX = 2243;
    

    // the joystick values are oriented such that
    // (0, 0) is the top-right corner

    // -1: right, 0: neutral, 1: left
    int8_t x_curr_dir_state_ = 0;
    int8_t y_curr_dir_state_ = 0;

    int8_t x_prev_dir_state_ = 0;
    int8_t y_prev_dir_state_ = 0;

    // [-1, 1]
    float x_val_ = 0.0f;
    float y_val_ = 0.0f;

    
    float continuous_dz_;
    float directional_dz_;
};