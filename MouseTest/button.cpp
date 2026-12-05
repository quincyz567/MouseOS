#include "button.h"
#include <esp32-hal-gpio.h>

Button::Button(int16_t pin) : pin_(pin), 
							previous_(false), 
							current_(false) {}

void Button::init() {
  	pinMode(pin_, INPUT_PULLUP);
	current_ = digitalRead(pin_) == LOW;
	previous_ = current_;
}

bool Button::isPressed() const {
	return current_;
}

bool Button::justPressed() const {
	return previous_ == false && current_ == true;
}

bool Button::justReleased() const {
	return previous_ == true && current_ == false;
}

void Button::update() {
	previous_ = current_;
	current_ = digitalRead(pin_) == LOW;
}