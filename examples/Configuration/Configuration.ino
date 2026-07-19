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
  
  // --- CUSTOMIZATION OPTIONS ---
  
  // 1. Eye Size (Width, Height in pixels)
  // Syntax: setEyeSize(uint8_t width, uint8_t height)
  eyes.setEyeSize(24, 24); 
  
  // 2. Eye Spacing (Distance between the two eyes in pixels)
  // Syntax: setSpacing(uint8_t spacing)
  eyes.setSpacing(12); // Adjust this to move eyes closer or further apart
  
  // 3. Border Radius (How rounded the corners of the eyes are)
  // Syntax: setBorderRadius(uint8_t radius)
  eyes.setBorderRadius(6); // Lower number = more square, Higher number = more round
  
  // 4. Animation Speed Multiplier (1.0 is default, lower is slower, higher is faster)
  // Syntax: setSpeed(float speedMultiplier)
  eyes.setSpeed(0.8); 
  
  // 5. Frame Rate (Frames Per Second)
  // Syntax: setFPS(uint8_t fps)
  eyes.setFPS(30); // Higher means smoother animation, default is 30
  
  // -----------------------------
  
  // We disable auto features for this basic demo to keep it simple
  eyes.enableAutoBlink(false);
  eyes.enableIdle(false);
  
  // Set a specific emotion for demonstration
  eyes.setEmotion(EMO_HAPPY);
}

void loop() {
  // Update the animation engine
  eyes.update();

  static unsigned long lastChange = 0;
  static int state = 0;

  // Change eye configurations every 3 seconds to demonstrate dynamic changes
  if (millis() - lastChange > 3000) {
    lastChange = millis();

    switch (state) {
      case 0: 
        eyes.setEyeSize(24, 24); 
        eyes.setSpacing(12);
        eyes.setBorderRadius(6);
        eyes.setEmotion(EMO_HAPPY);
        break;
      case 1: 
        eyes.setEyeSize(15, 30); // Tall eyes
        eyes.setSpacing(5);      // Close together
        eyes.setBorderRadius(2); // Square corners
        eyes.setEmotion(EMO_SURPRISED);
        break;
      case 2: 
        eyes.setEyeSize(30, 15); // Wide eyes
        eyes.setSpacing(20);     // Far apart
        eyes.setBorderRadius(8); // Very round corners
        eyes.setEmotion(EMO_SLEEPY);
        break;
    }

    state++;
    if (state > 2) state = 0;
  }
}
