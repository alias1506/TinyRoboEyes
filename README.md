# TinyRoboEyes

A high-performance, object-oriented robot eyes animation library for monochrome OLED displays using the [U8g2](https://github.com/olikraus/u8g2) graphics library.

## Features

- **Non-blocking Animation Engine:** Built on delta-time (`millis()`), `delay()` is never used.
- **Hardware Agnostic:** Uses the generic U8g2 API, meaning it works on SSD1306, SH1106, SH1107, and any other display supported by U8g2.
- **Auto-Scaling:** Automatically scales eye width, height, spacing, and radius according to your display resolution (e.g., 72x40, 128x64).
- **16 Highly Animated Emotions:** Support for `HAPPY`, `SAD`, `ANGRY`, `SURPRISED`, `SLEEPY`, `CONFUSED`, `CURIOUS`, `LOVE`, `BORED`, `TIRED`, `SCARED`, `DIZZY`, `DEAD`, `CRYING`, and `LAUGHING`. Many emotions feature custom particle and shape animations (e.g., falling tears, spinning spirals, heartbeat pulsing, and short-circuit glitches).
- **Movements:** Look `LEFT`, `RIGHT`, `UP`, `DOWN`, `CENTER`, and `RANDOM` (including 8-way diagonal looking).
- **Auto-Blink and Idle:** Built-in timers for automatic blinking and random idle looking.

## Installation

1. Download this repository as a `.zip` file.
2. Open the Arduino IDE.
3. Go to **Sketch** -> **Include Library** -> **Add .ZIP Library**.
4. Select the downloaded `.zip` file.
5. Make sure you also have the **U8g2** library installed via the Library Manager.

## API Documentation

### Initialization

```cpp
#include <U8g2lib.h>
#include <TinyRoboEyes.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
TinyRoboEyes eyes(u8g2);

void setup() {
  u8g2.begin();
  eyes.begin();
}

void loop() {
  eyes.update(); // Call as often as possible
}
```

### Methods

- `begin()`: Initialize default sizing and states.
- `update()`: Update timers, interpolate physics, and render the eyes. Must be called frequently in `loop()`.
- `look(EyeDirection, uint32_t duration = 0)`: `DIR_CENTER`, `DIR_LEFT`, `DIR_RIGHT`, `DIR_UP`, `DIR_DOWN`, `DIR_RANDOM`, plus 4 diagonal directions. Use duration to look briefly before reverting.
- `center()`: Convenience for `look(DIR_CENTER)`.
- `setEmotion(EyeEmotion, uint32_t duration = 0)`: Set current emotion (e.g., `EMO_HAPPY`, `EMO_LAUGHING`, `EMO_CRYING`). Optional duration will revert to the previous emotion automatically!
- `blink()`: Trigger a manual blink.
- `doubleBlink()`: Trigger a rapid double blink.
- `wink(WinkSide)`: Wink left or right eye.
- `sleep()`: Close eyes and enter sleep mode. Emits animated "Zzz" particles if sleeping.
- `wake()`: Wake up from sleep mode, cleanly restoring the eye state.
- `enableAutoBlink(bool)`: Enable/disable automatic blinking (default: true).
- `setMovement(bool)`: Enable/disable idle looking around (alias for enableIdle).
- `playEmotions(bool, uint32_t interval = 3000)`: Automatically cycle through all emotions.
- `setSpeed(float)`: Adjust the animation interpolation speed (default: 1.0).
- `setEyeSize(uint8_t w, uint8_t h)`, `setSpacing(uint8_t)`, `setBorderRadius(uint8_t)`: Override the auto-scaled default dimensions manually.
- `setFPS(uint8_t)`: Set the maximum framerate cap (default: 60).

## Supported Displays

Any monochrome display supported by `U8g2`. This includes, but is not limited to:
- 0.42" SSD1306 72x40
- 0.96" SSD1306 128x64
- 1.3" SH1106 128x64



## License

MIT License
