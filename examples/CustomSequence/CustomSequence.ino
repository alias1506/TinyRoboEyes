#include <Wire.h>
#include <U8g2lib.h>
#include <TinyRoboEyes.h>

// Initialize your display. 
// Change this line depending on your actual display!
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// For 72x40 display use: U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

TinyRoboEyes eyes(u8g2);

unsigned long lastActionTime = 0;
int sequenceStep = 0;

void setup() {
  Wire.begin();
  Wire.setClock(400000); // Fast I2C

  u8g2.begin();
  eyes.begin();
  
  // Enable automatic blinking for realism
  eyes.enableAutoBlink(true);
  
  // Adjust animation speed! 1.0 is default, 2.0 is fast, 0.5 is slow.
  eyes.setSpeed(1.2); 
  
  // Disable the automatic behaviors because we want to write a custom sequence!
  eyes.setMovement(false);
  eyes.playEmotions(false); 
}

void loop() {
  // Always call update() in your loop to keep the animation running!
  eyes.update(); 

  // --- CUSTOM SEQUENCE ---
  // Act like a director: change what the eyes are doing every 4 seconds (4000ms)
  if (millis() - lastActionTime >= 4000) { 
    lastActionTime = millis();
    
    switch (sequenceStep) {
      case 0: 
        eyes.setEmotion(EMO_LOVE); // Heartbeat pulse!
        break;
      case 1: 
        eyes.setEmotion(EMO_DIZZY); // Spinning spirals!
        break;
      case 2: 
        eyes.setEmotion(EMO_SCARED); // Trembling in fear!
        break;
      case 3: 
        eyes.setEmotion(EMO_LAUGHING); // Bouncing belly laugh!
        break;
      case 4: 
        eyes.setEmotion(EMO_CRYING); // Falling tears!
        break;
      case 5: 
        eyes.setEmotion(EMO_DEAD); // Short-circuit glitching!
        break;
      case 6:
        eyes.setEmotion(EMO_SLEEPY, 3500); // Sleep and auto-wake after 3.5 seconds
        break;
    }
    
    sequenceStep++; // Move to the next step
    if (sequenceStep > 6) {
      sequenceStep = 0; // Restart sequence from the beginning!
    }
  }
}
