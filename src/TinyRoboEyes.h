#ifndef TINY_ROBO_EYES_H
#define TINY_ROBO_EYES_H

#include <Arduino.h>
#include <U8g2lib.h>

/**
 * @brief Direction enum for looking
 */
enum EyeDirection {
    DIR_CENTER = 0,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_UP,
    DIR_DOWN,
    DIR_UP_LEFT,
    DIR_UP_RIGHT,
    DIR_DOWN_LEFT,
    DIR_DOWN_RIGHT,
    DIR_RANDOM
};

/**
 * @brief Emotion enum for the eyes
 */
enum EyeEmotion {
    EMO_DEFAULT = 0,
    EMO_HAPPY,
    EMO_ANGRY,
    EMO_SAD,
    EMO_SLEEPY,
    EMO_SURPRISED,
    EMO_CONFUSED,
    EMO_CURIOUS,
    EMO_LOVE,
    EMO_BORED,
    EMO_TIRED,
    EMO_SCARED,
    EMO_DIZZY,
    EMO_DEAD,
    EMO_CRYING,
    EMO_LAUGHING,
    EMO_BLINK
};

/**
 * @brief Shapes for the eyes
 */
enum EyeShape {
    SHAPE_ROUNDED_RECT = 0,
    SHAPE_CIRCLE,
    SHAPE_SQUINT,
    SHAPE_WIDE,
    SHAPE_SLEEPY,
    SHAPE_NARROW,
    SHAPE_HAPPY_CURVE,
    SHAPE_ANGRY_SLANT,
    SHAPE_LOVE_HEART,
    SHAPE_DEAD_X,
    SHAPE_SAD_DROOP,
    SHAPE_CURIOUS_OVAL,
    SHAPE_SPIRAL
};

/**
 * @brief Wink side
 */
enum WinkSide {
    WINK_LEFT = 0,
    WINK_RIGHT
};

/**
 * @struct EyeState
 * @brief Holds the current physical state of a single eye
 */
struct EyeState {
    float x;
    float y;
    float width;
    float height;
    float radius;
    EyeShape shape;
};

/**
 * @class TinyRoboEyes
 * @brief A library for animating robot eyes on U8g2 compatible displays.
 */
class TinyRoboEyes {
public:
    /**
     * @brief Constructor
     * @param u8g2 Reference to the U8g2 object
     */
    TinyRoboEyes(U8G2 &u8g2);

    /**
     * @brief Initialize the eyes. Must be called in setup().
     */
    void begin();

    /**
     * @brief Update the animation state. Must be called frequently in loop().
     */
    void update();

    // --- Movement ---
    void look(EyeDirection dir, uint32_t duration = 0);
    void center();

    // --- Emotion ---
    void setEmotion(EyeEmotion emotion, uint32_t duration = 0);

    // --- Blinking ---
    void blink();
    void wink(WinkSide side);
    void doubleBlink();
    
    // --- Special ---
    void sleep();
    void wake();

    // --- Configuration ---
    void enableAutoBlink(bool enable);
    void enableIdle(bool enable);
    void setMovement(bool moving); // Alias for enableIdle
    void playEmotions(bool enable, uint32_t interval = 3000);
    
    void setFPS(uint8_t fps);
    void setSpeed(float speedMultiplier);
    
    void setEyeSize(uint8_t width, uint8_t height);
    void setSpacing(uint8_t spacing);
    void setBorderRadius(uint8_t radius);

private:
    U8G2 &_u8g2;

    // Configuration
    uint8_t _displayW;
    uint8_t _displayH;
    
    uint8_t _defaultWidth;
    uint8_t _defaultHeight;
    uint8_t _defaultSpacing;
    uint8_t _defaultRadius;
    
    uint8_t _fps;
    float _speedMulti;
    uint32_t _frameInterval;

    bool _autoBlink;
    bool _idleEnabled;
    bool _isSleeping;
    
    bool _playEmotionsEnabled;
    uint32_t _emotionInterval;
    uint32_t _lastEmotionTime;

    uint32_t _emotionDuration;
    uint32_t _emotionStartTime;

    uint32_t _dirDuration;
    uint32_t _dirStartTime;

    // State
    EyeEmotion _currentEmotion;
    EyeDirection _currentDir;
    
    EyeState _leftEyeCurrent;
    EyeState _rightEyeCurrent;
    
    EyeState _leftEyeTarget;
    EyeState _rightEyeTarget;

    // Timers
    uint32_t _lastUpdate;
    uint32_t _lastBlinkTime;
    uint32_t _nextBlinkDelay;
    
    uint32_t _lastIdleTime;
    uint32_t _nextIdleDelay;
    
    bool _isBlinking;
    uint8_t _blinkPhase; // 0: closing, 1: opening
    uint32_t _blinkPhaseStart;

    // Sleep animation state
    uint8_t _sleepPhase;
    uint32_t _sleepPhaseStart;

    // Internal methods
    void applyEmotion(EyeEmotion emo, EyeState &l, EyeState &r);
    void applyDirection(EyeDirection dir, EyeState &l, EyeState &r);
    void updatePhysics(float dt);
    float lerp(float a, float b, float t);
    void drawEye(const EyeState &eye);
};

#endif // TINY_ROBO_EYES_H
