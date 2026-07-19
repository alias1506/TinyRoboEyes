#include <U8g2lib.h>
#include <Wire.h>
#include <TinyRoboEyes.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
TinyRoboEyes eyes(u8g2);

void setup() {
  Wire.begin();
  Wire.setClock(400000); 

  u8g2.begin();
  eyes.begin();
  
  // By default, auto blink and idle looking are enabled.
  // We explicitly enable them here just to be clear.
  eyes.enableAutoBlink(true);
  eyes.enableIdle(true);

  // Set the default emotion to curious
  eyes.setEmotion(EMO_DEFAULT);
}

void loop() {
  // Just calling update() is enough! 
  // The library handles blinking and random looking automatically.
  eyes.update();
}
