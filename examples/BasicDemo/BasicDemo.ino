#include <U8g2lib.h>
#include <Wire.h>
#include <TinyRoboEyes.h>

// Initialize your display. 
// Change this line depending on your actual display!
// Examples:
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

TinyRoboEyes eyes(u8g2);

void setup() {
  Wire.begin();
  Wire.setClock(400000); // 400kHz I2C for better performance

  u8g2.begin();
  
  // Initialize the eyes library
  eyes.begin();
  
  // We disable auto features for this basic demo
  eyes.enableAutoBlink(false);
  eyes.enableIdle(false);
}

void loop() {
  // Update the animation engine
  eyes.update();

  static unsigned long lastChange = 0;
  static int state = 0;

  // Change state every 1.5 seconds
  if (millis() - lastChange > 1500) {
    lastChange = millis();

    switch (state) {
      case 0: eyes.look(DIR_LEFT); break;
      case 1: eyes.look(DIR_RIGHT); break;
      case 2: eyes.look(DIR_UP); break;
      case 3: eyes.look(DIR_DOWN); break;
      case 4: eyes.center(); break;
      case 5: eyes.blink(); break;
    }

    state++;
    if (state > 5) state = 0;
  }
}
