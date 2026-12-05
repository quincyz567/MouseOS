#pragma once
#include <stdint.h>

class Button {

  public:

    Button(int16_t pin);

	void init();

	bool isPressed() const ;

	bool justPressed() const ;

	bool justReleased() const ; 

	void update();

  private:

	int16_t pin_;

	bool previous_;

	bool current_;


};