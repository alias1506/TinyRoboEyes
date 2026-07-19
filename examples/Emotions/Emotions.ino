#include <U8g2lib.h>
#include <Wire.h>
#include <TinyRoboEyes.h>

// Initialize your display. 
// Change this line depending on your actual display!
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
// For 72x40 display use: U8G2_SSD1306_72X40_ER_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

TinyRoboEyes eyes(u8g2);

void setup() {
  Wire.begin();
  Wire.setClock(400000); 

  u8g2.begin();
  eyes.begin();
  
  // Enable auto blinking
  eyes.enableAutoBlink(true);

  // ---------------------------------------------------------
  // BEHAVIOR & SPEED CONFIGURATION (Uncomment to try!)
  // ---------------------------------------------------------
  
  // You can adjust how fast the eyes move and transition!
  // Default is 1.0. Try 0.5 for very slow, or 2.0 for very fast.
  // eyes.setSpeed(1.5); 

  // 1. Idle Movement (Eyes dart around randomly, including diagonals!)
  // eyes.setMovement(true); 

  // 2. Play All Emotions (Cycles through all emotions automatically)
  // eyes.playEmotions(true, 3000); // Changes every 3 seconds

  // ---------------------------------------------------------
  // STATIC EMOTIONS & DIRECTIONS (Uncomment ONE to try!)
  // ---------------------------------------------------------
  
  // --- Emotions ---
  // eyes.setEmotion(EMO_DEFAULT);
  // eyes.setEmotion(EMO_HAPPY);
  // eyes.setEmotion(EMO_SAD);
  // eyes.setEmotion(EMO_ANGRY);
  // eyes.setEmotion(EMO_CURIOUS);
  // eyes.setEmotion(EMO_SURPRISED);
  // eyes.setEmotion(EMO_CONFUSED);
  // eyes.setEmotion(EMO_LOVE);
  // eyes.setEmotion(EMO_BORED);
  // eyes.setEmotion(EMO_TIRED);
  // eyes.setEmotion(EMO_SCARED);
  // eyes.setEmotion(EMO_DIZZY);
  // eyes.setEmotion(EMO_DEAD);
  // eyes.setEmotion(EMO_CRYING);
  // eyes.setEmotion(EMO_LAUGHING);
  // eyes.setEmotion(EMO_SLEEPY);
  
  // --- Look Directions (Works best with idle movement OFF) ---
  // eyes.look(DIR_UP);
  // eyes.look(DIR_DOWN);
  // eyes.look(DIR_LEFT);
  // eyes.look(DIR_RIGHT);
  // eyes.look(DIR_UP_LEFT);
  // eyes.look(DIR_UP_RIGHT);
  // eyes.look(DIR_DOWN_LEFT);
  // eyes.look(DIR_DOWN_RIGHT);
  // eyes.look(DIR_RANDOM);
}

void loop() {
  // Always call update() in your loop to keep the animation running!
  eyes.update();
}
