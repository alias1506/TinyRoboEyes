#include <U8g2lib.h>
#include <Wire.h>
#include <TinyRoboEyes.h>

// Simulated joystick pins (Analog)
const int PIN_X = A0;
const int PIN_Y = A1;
const int PIN_BTN = 2;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
TinyRoboEyes eyes(u8g2);

void setup() {
  Wire.begin();
  Wire.setClock(400000); 
  
  pinMode(PIN_BTN, INPUT_PULLUP);

  u8g2.begin();
  eyes.begin();
  
  // Disable idle so it only moves via joystick
  eyes.enableIdle(false);
}

void loop() {
  eyes.update();

  int x = analogRead(PIN_X);
  int y = analogRead(PIN_Y);

  // Map analog values to direction
  if (x < 400) {
    eyes.look(DIR_LEFT);
  } else if (x > 600) {
    eyes.look(DIR_RIGHT);
  } else if (y < 400) {
    eyes.look(DIR_UP);
  } else if (y > 600) {
    eyes.look(DIR_DOWN);
  } else {
    eyes.center();
  }

  // Sleep if button is held
  if (digitalRead(PIN_BTN) == LOW) {
    eyes.sleep();
  } else {
    eyes.wake();
  }
}
