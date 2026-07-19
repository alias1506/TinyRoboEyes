#include "TinyRoboEyes.h"

// Math utility
float TinyRoboEyes::lerp(float a, float b, float t) {
    return a + t * (b - a);
}

TinyRoboEyes::TinyRoboEyes(U8G2 &u8g2) 
    : _u8g2(u8g2),
      _fps(60),
      _speedMulti(1.0f),
      _autoBlink(true),
      _idleEnabled(true),
      _isSleeping(false),
      _currentEmotion(EMO_DEFAULT),
      _currentDir(DIR_CENTER),
      _isBlinking(false),
      _blinkPhase(0),
      _playEmotionsEnabled(false),
      _emotionInterval(3000),
      _lastEmotionTime(0)
{
}

void TinyRoboEyes::begin() {
    _displayW = _u8g2.getDisplayWidth();
    _displayH = _u8g2.getDisplayHeight();
    
    // Auto-scale defaults based on display size
    _defaultWidth = _displayW / 5;
    _defaultHeight = _displayH / 2;
    _defaultSpacing = _displayW / 10;
    _defaultRadius = _defaultWidth / 4;
    
    if (_defaultWidth == 0) _defaultWidth = 4;
    if (_defaultHeight == 0) _defaultHeight = 4;
    
    _frameInterval = 1000 / _fps;
    _lastUpdate = millis();
    
    _nextBlinkDelay = random(2000, 5000);
    _lastBlinkTime = _lastUpdate;
    
    _nextIdleDelay = random(1000, 3000);
    _lastIdleTime = _lastUpdate;
    _lastEmotionTime = _lastUpdate;
    
    // Initialize state
    center();
    setEmotion(EMO_DEFAULT);
    
    _leftEyeCurrent = _leftEyeTarget;
    _rightEyeCurrent = _rightEyeTarget;
}

void TinyRoboEyes::enableAutoBlink(bool enable) {
    _autoBlink = enable;
}

void TinyRoboEyes::enableIdle(bool enable) {
    _idleEnabled = enable;
}

void TinyRoboEyes::setMovement(bool moving) {
    _idleEnabled = moving;
}

void TinyRoboEyes::playEmotions(bool enable, uint32_t interval) {
    _playEmotionsEnabled = enable;
    _emotionInterval = interval;
}

void TinyRoboEyes::setFPS(uint8_t fps) {
    _fps = fps > 0 ? fps : 1;
    _frameInterval = 1000 / _fps;
}

void TinyRoboEyes::setSpeed(float speedMultiplier) {
    _speedMulti = speedMultiplier;
}

void TinyRoboEyes::setEyeSize(uint8_t width, uint8_t height) {
    _defaultWidth = width;
    _defaultHeight = height;
    setEmotion(_currentEmotion);
}

void TinyRoboEyes::setSpacing(uint8_t spacing) {
    _defaultSpacing = spacing;
    setEmotion(_currentEmotion);
}

void TinyRoboEyes::setBorderRadius(uint8_t radius) {
    _defaultRadius = radius;
    setEmotion(_currentEmotion);
}

void TinyRoboEyes::look(EyeDirection dir, uint32_t duration) {
    if (_isSleeping) return;
    
    if (dir == DIR_RANDOM) {
        dir = (EyeDirection)random(0, 9); // 0 to 8
    }
    _currentDir = dir;
    applyDirection(_currentDir, _leftEyeTarget, _rightEyeTarget);
    
    _dirDuration = duration;
    if (duration > 0) {
        _dirStartTime = millis();
    }
}

void TinyRoboEyes::center() {
    look(DIR_CENTER);
}

void TinyRoboEyes::setEmotion(EyeEmotion emotion, uint32_t duration) {
    if (emotion == EMO_BLINK) {
        blink();
        return; 
    }
    
    if (emotion == EMO_SLEEPY) {
        if (!_isSleeping) sleep();
    } else {
        if (_isSleeping) wake(); // This opens the eyes back up
        
        _currentEmotion = emotion;
        applyEmotion(_currentEmotion, _leftEyeTarget, _rightEyeTarget);
        applyDirection(_currentDir, _leftEyeTarget, _rightEyeTarget);
    }
    
    _emotionDuration = duration;
    if (duration > 0) {
        _emotionStartTime = millis();
    }
}

void TinyRoboEyes::blink() {
    if (_isSleeping || _isBlinking) return;
    _isBlinking = true;
    _blinkPhase = 0;
    _blinkPhaseStart = millis();
}

void TinyRoboEyes::wink(WinkSide side) {
    blink();
}

void TinyRoboEyes::doubleBlink() {
    blink();
}

void TinyRoboEyes::sleep() {
    if (_isSleeping) return;
    _isSleeping = true;
    _currentEmotion = EMO_SLEEPY;
    
    // Start falling asleep sequence (Phase 1: directly to sleep)
    _sleepPhase = 1;
    _sleepPhaseStart = millis();
    
    _leftEyeTarget.height = 2;
    _rightEyeTarget.height = 2;
    _leftEyeTarget.y = _displayH / 2.0f + 5;
    _rightEyeTarget.y = _displayH / 2.0f + 5;
}

void TinyRoboEyes::wake() {
    _isSleeping = false;
    _sleepPhase = 0;
    // Wake up into whatever emotion we were currently in, rather than forcing DEFAULT!
    applyEmotion(_currentEmotion, _leftEyeTarget, _rightEyeTarget);
    center();
}

void TinyRoboEyes::applyEmotion(EyeEmotion emo, EyeState &l, EyeState &r) {
    float cx = _displayW / 2.0f;
    float cy = _displayH / 2.0f;
    
    l.width = _defaultWidth;
    l.height = _defaultHeight;
    l.radius = _defaultRadius;
    l.shape = SHAPE_ROUNDED_RECT;
    
    r.width = _defaultWidth;
    r.height = _defaultHeight;
    r.radius = _defaultRadius;
    r.shape = SHAPE_ROUNDED_RECT;

    switch (emo) {
        case EMO_HAPPY:
            l.shape = SHAPE_HAPPY_CURVE;
            r.shape = SHAPE_HAPPY_CURVE;
            break;
        case EMO_LOVE:
            l.shape = SHAPE_LOVE_HEART;
            r.shape = SHAPE_LOVE_HEART;
            // The default eye is 24x40 (a tall rectangle). A 24x40 heart looks like a stretched carrot!
            // We widen it and shorten it to give it a proper, beautiful 1:1 heart aspect ratio!
            l.width = _defaultWidth * 1.5f; 
            r.width = _defaultWidth * 1.5f;
            l.height = _defaultHeight * 0.85f;
            r.height = _defaultHeight * 0.85f;
            l.y += 2; // Shift down slightly to stay centered
            r.y += 2;
            break;
        case EMO_SAD:
            l.shape = SHAPE_SAD_DROOP;
            r.shape = SHAPE_SAD_DROOP;
            break;
        case EMO_ANGRY:
            l.shape = SHAPE_ANGRY_SLANT;
            r.shape = SHAPE_ANGRY_SLANT;
            break;
        case EMO_CURIOUS:
            l.shape = SHAPE_CURIOUS_OVAL;
            r.shape = SHAPE_CURIOUS_OVAL;
            l.height = _defaultHeight * 1.3f;
            r.height = _defaultHeight * 1.3f;
            break;
        case EMO_SURPRISED:
            l.shape = SHAPE_CIRCLE;
            r.shape = SHAPE_CIRCLE;
            l.width = _defaultHeight;
            r.width = _defaultHeight;
            l.radius = _defaultHeight / 2.0f;
            r.radius = _defaultHeight / 2.0f;
            break;
        case EMO_CONFUSED:
            l.shape = SHAPE_CIRCLE;
            r.shape = SHAPE_SQUINT;
            l.width = _defaultHeight;
            l.radius = _defaultHeight / 2.0f;
            r.height = _defaultHeight * 0.4f;
            break;
        case EMO_BORED:
            l.shape = SHAPE_ROUNDED_RECT;
            r.shape = SHAPE_ROUNDED_RECT;
            l.height = _defaultHeight * 0.3f; // Very squinted/flat
            r.height = _defaultHeight * 0.3f;
            l.width = _defaultWidth * 1.1f; // Slightly wider
            r.width = _defaultWidth * 1.1f;
            break;
        case EMO_TIRED:
            // Exhausted look: One eye droopy and half-open, the other flat and barely open!
            l.shape = SHAPE_SAD_DROOP;
            r.shape = SHAPE_ROUNDED_RECT;
            l.height = _defaultHeight * 0.5f;
            r.height = _defaultHeight * 0.25f;
            l.y += 4;
            r.y += 6;
            break;
        case EMO_SCARED:
            // Terrified look: Tall, thin, wide-open eyes with sharp corners!
            l.shape = SHAPE_ROUNDED_RECT;
            r.shape = SHAPE_ROUNDED_RECT;
            l.height = _defaultHeight * 1.15f;
            r.height = _defaultHeight * 1.15f;
            l.width = _defaultWidth * 0.7f;
            r.width = _defaultWidth * 0.7f;
            l.radius = 2; // sharper corners look more tense
            r.radius = 2;
            break;
        case EMO_DIZZY:
            l.shape = SHAPE_SPIRAL;
            r.shape = SHAPE_SPIRAL;
            // Make them perfectly round for the spirals
            l.width = _defaultHeight * 0.8f;
            r.width = _defaultHeight * 0.8f;
            l.height = _defaultHeight * 0.8f;
            r.height = _defaultHeight * 0.8f;
            break;
        case EMO_DEAD:
            l.shape = SHAPE_DEAD_X;
            r.shape = SHAPE_DEAD_X;
            // Bounding box size exactly the same as default
            l.width = _defaultWidth;
            r.width = _defaultWidth;
            l.height = _defaultHeight;
            r.height = _defaultHeight;
            break;
        case EMO_CRYING:
            l.shape = SHAPE_SAD_DROOP;
            r.shape = SHAPE_SAD_DROOP;
            // Make eyes smaller and shift them up to make room for falling tears!
            l.height = _defaultHeight * 0.6f;
            r.height = _defaultHeight * 0.6f;
            l.width = _defaultWidth * 0.9f;
            r.width = _defaultWidth * 0.9f;
            l.y -= 4;
            r.y -= 4;
            break;
        case EMO_LAUGHING:
            l.shape = SHAPE_HAPPY_CURVE;
            r.shape = SHAPE_HAPPY_CURVE;
            // Squinting hard from laughing!
            l.width = _defaultWidth * 1.1f;
            r.width = _defaultWidth * 1.1f;
            l.height = _defaultHeight * 0.7f;
            r.height = _defaultHeight * 0.7f;
            l.y -= 2;
            r.y -= 2;
            break;
        default:
            // DEFAULT / NORMAL
            break;
    }
}

void TinyRoboEyes::applyDirection(EyeDirection dir, EyeState &l, EyeState &r) {
    float cx = _displayW / 2.0f;
    float cy = _displayH / 2.0f;
    
    float lx = cx - _defaultSpacing / 2.0f - l.width / 2.0f;
    float rx = cx + _defaultSpacing / 2.0f + r.width / 2.0f;
    float y = cy;

    float offset = _displayW / 8.0f;
    
    switch (dir) {
        case DIR_LEFT:  lx -= offset; rx -= offset; break;
        case DIR_RIGHT: lx += offset; rx += offset; break;
        case DIR_UP:    y -= offset; break;
        case DIR_DOWN:  y += offset; break;
        case DIR_UP_LEFT:    lx -= offset; rx -= offset; y -= offset; break;
        case DIR_UP_RIGHT:   lx += offset; rx += offset; y -= offset; break;
        case DIR_DOWN_LEFT:  lx -= offset; rx -= offset; y += offset; break;
        case DIR_DOWN_RIGHT: lx += offset; rx += offset; y += offset; break;
        case DIR_CENTER: default: break;
    }

    l.x = lx; l.y = y;
    r.x = rx; r.y = y;
}

void TinyRoboEyes::updatePhysics(float dt) {
    float t = dt * 10.0f * _speedMulti; // Animation speed factor
    if (t > 1.0f) t = 1.0f;

    _leftEyeCurrent.x = lerp(_leftEyeCurrent.x, _leftEyeTarget.x, t);
    _leftEyeCurrent.y = lerp(_leftEyeCurrent.y, _leftEyeTarget.y, t);
    _leftEyeCurrent.width = lerp(_leftEyeCurrent.width, _leftEyeTarget.width, t);
    _leftEyeCurrent.height = lerp(_leftEyeCurrent.height, _leftEyeTarget.height, t);
    _leftEyeCurrent.radius = lerp(_leftEyeCurrent.radius, _leftEyeTarget.radius, t);
    _leftEyeCurrent.shape = _leftEyeTarget.shape;

    _rightEyeCurrent.x = lerp(_rightEyeCurrent.x, _rightEyeTarget.x, t);
    _rightEyeCurrent.y = lerp(_rightEyeCurrent.y, _rightEyeTarget.y, t);
    _rightEyeCurrent.width = lerp(_rightEyeCurrent.width, _rightEyeTarget.width, t);
    _rightEyeCurrent.height = lerp(_rightEyeCurrent.height, _rightEyeTarget.height, t);
    _rightEyeCurrent.radius = lerp(_rightEyeCurrent.radius, _rightEyeTarget.radius, t);
    _rightEyeCurrent.shape = _rightEyeTarget.shape;
}

void TinyRoboEyes::update() {
    uint32_t now = millis();
    if (now - _lastUpdate < _frameInterval) return;
    
    float dt = (now - _lastUpdate) / 1000.0f;
    _lastUpdate = now;

    // Handle Auto-Revert Duration for Emotion
    if (_emotionDuration > 0 && (now - _emotionStartTime >= _emotionDuration)) {
        _emotionDuration = 0;
        setEmotion(EMO_DEFAULT); 
    }

    // (No complex sleep phases needed anymore, sleepy just goes straight to closed)

    // Handle Auto-Revert Duration for Look Direction
    if (_dirDuration > 0 && (now - _dirStartTime >= _dirDuration)) {
        _dirDuration = 0;
        look(DIR_CENTER); 
    }

    // Handle Auto Blink
    if (_autoBlink && !_isSleeping && !_isBlinking) {
        if (now - _lastBlinkTime > _nextBlinkDelay) {
            blink();
            _lastBlinkTime = now;
            _nextBlinkDelay = random(2000, 5000);
        }
    }

    // Handle Play Emotions cycling
    if (_playEmotionsEnabled && !_isSleeping) {
        if (now - _lastEmotionTime > _emotionInterval) {
            // Only change emotion if eyes are centered (don't overlap with movement)
            if (_currentDir == DIR_CENTER) {
                _lastEmotionTime = now;
                // Cycle between DEFAULT, HAPPY, SAD, ANGRY, CURIOUS
                EyeEmotion nextEmo;
                switch (_currentEmotion) {
                    case EMO_DEFAULT: nextEmo = EMO_HAPPY; break;
                    case EMO_HAPPY: nextEmo = EMO_SAD; break;
                    case EMO_SAD: nextEmo = EMO_ANGRY; break;
                    case EMO_ANGRY: nextEmo = EMO_CURIOUS; break;
                    case EMO_CURIOUS: nextEmo = EMO_DEFAULT; break;
                    default: nextEmo = EMO_DEFAULT; break;
                }
                setEmotion(nextEmo);
            }
        }
    }

    // Handle Idle movement
    bool recentlyChangedEmotion = (_playEmotionsEnabled && (now - _lastEmotionTime < 1500));
    
    if (_idleEnabled && !_isSleeping) {
        if (_currentDir == DIR_CENTER) {
            // Don't dart around if we just changed emotion
            if (!recentlyChangedEmotion && (now - _lastIdleTime > _nextIdleDelay)) {
                EyeDirection rdir = (EyeDirection)random(1, 9); // Exclude center (0), include diagonals
                applyDirection(rdir, _leftEyeTarget, _rightEyeTarget);
                _currentDir = rdir; // Track that we are looking away
                _lastIdleTime = now;
                _nextIdleDelay = random(1500, 4000);
            }
        } else {
            // We are looking away. Return to center after 1 second.
            if (now - _lastIdleTime > 1000) {
                applyDirection(DIR_CENTER, _leftEyeTarget, _rightEyeTarget);
                _currentDir = DIR_CENTER;
                _lastIdleTime = now; // Reset timer so it waits before darting again
            }
        }
    }

    // Physics
    updatePhysics(dt);

    // Blinking logic override
    float blinkLHeight = _leftEyeCurrent.height;
    float blinkRHeight = _rightEyeCurrent.height;
    EyeShape blinkLShape = _leftEyeCurrent.shape;
    EyeShape blinkRShape = _rightEyeCurrent.shape;
    
    if (_isBlinking) {
        uint32_t phaseTime = now - _blinkPhaseStart;
        float bSpeed = 400.0f / _speedMulti; // Slower, smoother blink
        
        // Force shape to Normal during the entire blink sequence
        blinkLShape = SHAPE_ROUNDED_RECT;
        blinkRShape = SHAPE_ROUNDED_RECT;
        
        if (_blinkPhase == 0) { 
            // Phase 0: Hold Normal before closing
            blinkLHeight = _defaultHeight;
            blinkRHeight = _defaultHeight;
            if (phaseTime > 200) { // Hold for 200ms
                _blinkPhase = 1;
                _blinkPhaseStart = now;
            }
        } else if (_blinkPhase == 1) { 
            // Phase 1: Closing
            float t = phaseTime / bSpeed;
            if (t >= 1.0f) {
                t = 1.0f;
                _blinkPhase = 2;
                _blinkPhaseStart = now;
            }
            blinkLHeight = lerp(_defaultHeight, 2, t);
            blinkRHeight = lerp(_defaultHeight, 2, t);
        } else if (_blinkPhase == 2) { 
            // Phase 2: Opening
            float t = phaseTime / bSpeed;
            if (t >= 1.0f) {
                t = 1.0f;
                _blinkPhase = 3;
                _blinkPhaseStart = now;
            }
            blinkLHeight = lerp(2, _defaultHeight, t);
            blinkRHeight = lerp(2, _defaultHeight, t);
        } else if (_blinkPhase == 3) {
            // Phase 3: Hold Normal after opening
            blinkLHeight = _defaultHeight;
            blinkRHeight = _defaultHeight;
            if (phaseTime > 200) { // Hold for 200ms
                _isBlinking = false;
            }
        }
    }

    // (We no longer need the linear _zzzYOffset accumulator, it will be calculated using sin() in the render loop)

    // Render loop
    _u8g2.firstPage();
    do {
        EyeState lDraw = _leftEyeCurrent; 
        lDraw.height = blinkLHeight;
        lDraw.shape = blinkLShape;
        
        EyeState rDraw = _rightEyeCurrent; 
        rDraw.height = blinkRHeight;
        rDraw.shape = blinkRShape;
        
        // Add a beating "pulse" animation when eyes are hearts!
        if (_currentEmotion == EMO_LOVE && lDraw.shape == SHAPE_LOVE_HEART) {
            float t = fmod(millis() / 1000.0f, 1.2f); // 1.2 second heartbeat loop (50 BPM)
            float pulse = 1.0f;
            
            if (t < 0.15f) {
                // First beat (lub)
                pulse = 1.0f + 0.15f * sin((t / 0.15f) * 3.14159f);
            } else if (t > 0.25f && t < 0.40f) {
                // Second beat (dub)
                pulse = 1.0f + 0.15f * sin(((t - 0.25f) / 0.15f) * 3.14159f);
            }
            
            lDraw.width *= pulse;
            lDraw.height *= pulse;
            rDraw.width *= pulse;
            rDraw.height *= pulse;
        }

        // Add a "shivering/trembling" animation when eyes are scared!
        if (_currentEmotion == EMO_SCARED) {
            // Rapid random shaking to simulate intense fear
            int8_t shakeX = random(-2, 3); // -2 to +2 pixels
            int8_t shakeY = random(-2, 3);
            lDraw.x += shakeX;
            lDraw.y += shakeY;
            rDraw.x += shakeX;
            rDraw.y += shakeY;
        }

        // Add a short-circuit "glitch" animation when eyes are DEAD!
        if (_currentEmotion == EMO_DEAD) {
            // 15% chance every frame to glitch horizontally
            if (random(0, 100) > 85) {
                int8_t glitchX = random(-4, 5); // Jerk left or right
                lDraw.x += glitchX;
                rDraw.x += glitchX;
            }
        }

        // Add falling tears animation when CRYING!
        if (_currentEmotion == EMO_CRYING) {
            float timeSec = millis() / 1000.0f;
            
            // Calculate a falling tear for left eye (speed 25px/sec, loops every ~15px)
            float tearFallLeft = fmod(timeSec * 25.0f, 15.0f);
            int16_t txL = (int16_t)lDraw.x;
            int16_t tyL = (int16_t)(lDraw.y + lDraw.height/2.0f + tearFallLeft);
            
            // Calculate falling tear for right eye (out of phase)
            float tearFallRight = fmod((timeSec + 0.35f) * 25.0f, 15.0f);
            int16_t txR = (int16_t)rDraw.x;
            int16_t tyR = (int16_t)(rDraw.y + rDraw.height/2.0f + tearFallRight);
            
            // Draw tears if they are still on screen
            if (tyL < _displayH) {
                // Draw a small 2x3 tear drop
                _u8g2.drawBox(txL - 1, tyL, 2, 3);
            }
            if (tyR < _displayH) {
                _u8g2.drawBox(txR - 1, tyR, 2, 3);
            }
        }

        // Add a "bouncing" belly-laugh animation when LAUGHING!
        if (_currentEmotion == EMO_LAUGHING) {
            float timeSec = millis() / 1000.0f;
            // Rapid bouncing up and down (5 bounces per second)
            int8_t laughBounce = (int8_t)(sin(timeSec * 30.0f) * 2.0f);
            
            // Occasionally pause the laughing so they "catch their breath"
            if (fmod(timeSec, 2.0f) < 1.5f) {
                lDraw.y += laughBounce;
                rDraw.y += laughBounce;
            }
        }
        
        drawEye(lDraw);
        drawEye(rDraw);
        
        // Only show Zzz if sleeping AND the eyes have physically finished closing (height is small)
        if (_isSleeping && _rightEyeCurrent.height <= 4.0f) {
            _u8g2.setFont(u8g2_font_5x7_tf);
            
            float timeSec = millis() / 1000.0f;
            float bob1 = sin(timeSec * 3.0f) * 3.0f; // Smooth bobbing up and down
            float bob2 = sin(timeSec * 3.0f + 3.14159f) * 3.0f; // Out of phase (opposite direction)
            
            // Small 'z' (moved up so it doesn't touch the eye)
            int16_t zx = (int16_t)(_rightEyeCurrent.x + 5);
            int16_t zy = (int16_t)(_rightEyeCurrent.y - 7 + bob1);
            _u8g2.drawStr(zx, zy, "z");
            
            // Larger 'Z' (moved up to maintain spacing)
            int16_t Zx = (int16_t)(_rightEyeCurrent.x + 10);
            int16_t Zy = (int16_t)(_rightEyeCurrent.y - 15 + bob2);
            _u8g2.drawStr(Zx, Zy, "Z");
        }
        
    } while (_u8g2.nextPage());
}

void TinyRoboEyes::drawEye(const EyeState &eye) {
    int16_t x = (int16_t)(eye.x - eye.width / 2.0f);
    int16_t y = (int16_t)(eye.y - eye.height / 2.0f);
    uint8_t w = (uint8_t)eye.width;
    uint8_t h = (uint8_t)eye.height;
    uint8_t r = (uint8_t)eye.radius;

    // U8g2 drawRBox behaves badly if radius is larger than half the width/height
    if (r > h / 2) r = h / 2;
    if (r > w / 2) r = w / 2;

    _u8g2.setDrawColor(1); // White

    switch (eye.shape) {
        case SHAPE_CIRCLE:
            _u8g2.drawDisc((u8g2_uint_t)eye.x, (u8g2_uint_t)eye.y, (u8g2_uint_t)(eye.width/2));
            break;
        case SHAPE_HAPPY_CURVE:
            // Draw a tall pill shape (perfect semi-circle on top)
            _u8g2.drawRBox(x, y, w, h, w/2);
            // Mask out a circle exactly at the bottom to create the sharp arched legs
            _u8g2.setDrawColor(0);
            _u8g2.drawDisc((u8g2_uint_t)eye.x, (u8g2_uint_t)(y + h), (u8g2_uint_t)(w/2));
            _u8g2.setDrawColor(1);
            break;
        case SHAPE_ANGRY_SLANT: {
            _u8g2.drawRBox(x, y, w, h, r);
            _u8g2.setDrawColor(0);
            bool isLeft = (eye.x < _displayW / 2.0f);
            if (isLeft) {
                // mask top right
                _u8g2.drawTriangle(x, y, x + w, y, x + w, y + h/2);
            } else {
                // mask top left
                _u8g2.drawTriangle(x, y, x + w, y, x, y + h/2);
            }
            _u8g2.setDrawColor(1);
            break;
        }
        case SHAPE_LOVE_HEART: {
            // Draw a scalable heart using geometry so it blinks correctly
            // Use (w+2)/4 so the two circles overlap slightly, preventing an ugly gap in the cleavage!
            int16_t rCircle = (w + 2) / 4; 
            if (rCircle > h / 3) rCircle = h / 3; // squish during blinks
            if (rCircle < 1) rCircle = 1;
            
            int16_t cy = y + rCircle;
            
            // Draw two top circles
            _u8g2.drawDisc(x + rCircle, cy, rCircle);
            _u8g2.drawDisc(x + w - rCircle, cy, rCircle);
            
            // Draw connecting V-shape triangle to form the bottom point
            _u8g2.drawTriangle(x, cy, x + w, cy, x + w/2, y + h);
            
            // Draw it one pixel lower as well to fix any low-res aliasing gaps in the U8g2 triangle renderer
            _u8g2.drawTriangle(x, cy+1, x + w, cy+1, x + w/2, y + h);
            break;
        }
        case SHAPE_SAD_DROOP: {
            _u8g2.drawRBox(x, y, w, h, r);
            _u8g2.setDrawColor(0);
            bool isLeft = (eye.x < _displayW / 2.0f);
            if (isLeft) {
                // mask top left (outer edge)
                _u8g2.drawTriangle(x, y, x + w, y, x, y + h/2);
            } else {
                // mask top right (outer edge)
                _u8g2.drawTriangle(x, y, x + w, y, x + w, y + h/2);
            }
            _u8g2.setDrawColor(1);
            break;
        }
        case SHAPE_CURIOUS_OVAL:
            _u8g2.drawRBox(x, y, w, h, w/2);
            break;
        case SHAPE_SPIRAL: {
            float timeSec = millis() / 1000.0f;
            float angleOffset = timeSec * 12.0f; // Spin rapidly!
            
            int16_t lastSx = -1, lastSy = -1;
            float maxR = (w / 2.0f);
            
            // Draw a spinning spiral using lines
            for (float a = 0; a < 3.14159f * 6; a += 0.4f) { // 3 full turns
                float rSpiral = (a / (3.14159f * 6)) * maxR;
                float currentAngle = a + angleOffset;
                
                int16_t sx = eye.x + cos(currentAngle) * rSpiral;
                // Multiply by (h/w) so it squishes properly when blinking!
                int16_t sy = eye.y + sin(currentAngle) * (rSpiral * ((float)h / w)); 
                
                if (lastSx != -1) {
                    _u8g2.drawLine(lastSx, lastSy, sx, sy);
                }
                lastSx = sx;
                lastSy = sy;
            }
            break;
        }
        case SHAPE_SQUINT:
            _u8g2.drawRBox(x, (u8g2_uint_t)eye.y - h/4, w, h/2, r/2);
            break;
        case SHAPE_DEAD_X: {
            // Inset the X to make it visually smaller and add more space between the eyes!
            int16_t insetX = 4;
            int16_t insetY = 4;
            
            // Draw a very bold, thick X (4 pixels thick)
            for (int i = -1; i <= 2; i++) {
                _u8g2.drawLine(x + insetX + i, y + insetY, x + w - insetX + i, y + h - insetY);
                _u8g2.drawLine(x + insetX, y + insetY + i, x + w - insetX, y + h - insetY + i);
                
                _u8g2.drawLine(x + insetX + i, y + h - insetY, x + w - insetX + i, y + insetY);
                _u8g2.drawLine(x + insetX, y + h - insetY + i, x + w - insetX, y + insetY + i);
            }
            break;
        }
        case SHAPE_ROUNDED_RECT:
        default:
            _u8g2.drawRBox(x, y, w, h, r);
            break;
    }
}
