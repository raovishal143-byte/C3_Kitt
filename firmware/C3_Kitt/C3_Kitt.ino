/*
  KITT centre-outward fading sequence — ESP32-C3 Super Mini

  EXISTING REPOSITORY WIRING (left to right):
    Left       -> GPIO1
    2nd left   -> GPIO10
    Centre     -> GPIO21
    2nd right  -> GPIO0
    Right      -> GPIO3

  Sequence:
    1) Centre GPIO21: 100% smoothly down to 30%, then stays at 30%
    2) Inner pair GPIO10 + GPIO0: 100% smoothly down to 30%, while centre stays at 30%
    3) Outer pair GPIO1 + GPIO3: 100% smoothly down to 30%, while previous stages stay at 30%
    Repeat continuously.

  Each LED uses its existing series resistor and common GND.
  PWM output is active-HIGH. No other hardware or pins are used.
*/

#include <Arduino.h>

constexpr uint8_t LED_LEFT        = 1;
constexpr uint8_t LED_INNER_LEFT  = 10;
constexpr uint8_t LED_CENTRE      = 21;
constexpr uint8_t LED_INNER_RIGHT = 0;
constexpr uint8_t LED_RIGHT       = 3;

constexpr uint8_t ALL_LEDS[] = {
  LED_LEFT, LED_INNER_LEFT, LED_CENTRE, LED_INNER_RIGHT, LED_RIGHT
};

constexpr uint8_t FULL_BRIGHTNESS = 255;  // 100%
constexpr uint8_t LOW_BRIGHTNESS  = 77;   // approx. 30%
constexpr uint8_t FADE_STEP       = 3;
constexpr uint16_t FADE_DELAY_MS  = 6;    // slightly faster fade

void allOff() {
  for (uint8_t i = 0; i < sizeof(ALL_LEDS) / sizeof(ALL_LEDS[0]); ++i) {
    analogWrite(ALL_LEDS[i], 0);
  }
}

void fadeGroup(const uint8_t *pins, uint8_t count) {
  // Start only this stage at full brightness. Earlier stages remain at 30%.
  for (uint8_t i = 0; i < count; ++i) {
    analogWrite(pins[i], FULL_BRIGHTNESS);
  }

  // Smoothly fade this stage from 100% to approximately 30%.
  for (int brightness = FULL_BRIGHTNESS;
       brightness >= LOW_BRIGHTNESS;
       brightness -= FADE_STEP) {
    for (uint8_t i = 0; i < count; ++i) {
      analogWrite(pins[i], brightness);
    }
    delay(FADE_DELAY_MS);
  }

  // Hold this stage at exactly the requested 30% PWM value.
  for (uint8_t i = 0; i < count; ++i) {
    analogWrite(pins[i], LOW_BRIGHTNESS);
  }
}

void setup() {
  for (uint8_t i = 0; i < sizeof(ALL_LEDS) / sizeof(ALL_LEDS[0]); ++i) {
    pinMode(ALL_LEDS[i], OUTPUT);
    analogWrite(ALL_LEDS[i], 0);
  }
}

void loop() {
  const uint8_t centre[] = { LED_CENTRE };
  const uint8_t innerPair[] = { LED_INNER_LEFT, LED_INNER_RIGHT };
  const uint8_t outerPair[] = { LED_LEFT, LED_RIGHT };

  // Clear the previous cycle once; do not clear between stages.
  allOff();

  fadeGroup(centre, 1);
  fadeGroup(innerPair, 2);
  fadeGroup(outerPair, 2);
}
