/*
  KITT centre-outward overlapping fade — ESP32-C3 Super Mini

  Existing wiring, left to right:
    GPIO1  = Left outer LED
    GPIO10 = Inner-left LED
    GPIO21 = Centre LED
    GPIO0  = Inner-right LED
    GPIO3  = Right outer LED

  Sequence:
    Stage 1: Centre fades 100% -> 30%.
    Stage 2: Inner pair fades 100% -> 30%; centre fades 30% -> 0% at the same time.
    Stage 3: Outer pair fades up 0% -> 100%, then fades 100% -> 0%;
             inner pair fades 30% -> 0% while the outer pair comes up.
    Repeat.

  No LEDs are held at 30% after their transition. PWM is active-HIGH.
*/

#include <Arduino.h>

constexpr uint8_t LED_LEFT         = 1;
constexpr uint8_t LED_INNER_LEFT   = 10;
constexpr uint8_t LED_CENTRE       = 21;
constexpr uint8_t LED_INNER_RIGHT  = 0;
constexpr uint8_t LED_RIGHT        = 3;

constexpr uint8_t FULL = 255;
constexpr uint8_t THIRTY_PERCENT = 77;
constexpr uint8_t FADE_STEPS = 60;
constexpr uint16_t STEP_DELAY_MS = 6;  // quicker, smooth transitions

void writePair(uint8_t leftPin, uint8_t rightPin, int brightness) {
  analogWrite(leftPin, constrain(brightness, 0, FULL));
  analogWrite(rightPin, constrain(brightness, 0, FULL));
}

void setup() {
  const uint8_t pins[] = {
    LED_LEFT, LED_INNER_LEFT, LED_CENTRE, LED_INNER_RIGHT, LED_RIGHT
  };

  for (uint8_t i = 0; i < sizeof(pins) / sizeof(pins[0]); ++i) {
    pinMode(pins[i], OUTPUT);
    analogWrite(pins[i], 0);
  }
}

void loop() {
  // Start each cycle from dark.
  analogWrite(LED_CENTRE, 0);
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, 0);
  writePair(LED_LEFT, LED_RIGHT, 0);

  // STAGE 1: centre fades from 100% to 30%.
  for (int b = FULL; b >= THIRTY_PERCENT; b -= 3) {
    analogWrite(LED_CENTRE, b);
    delay(STEP_DELAY_MS);
  }
  analogWrite(LED_CENTRE, THIRTY_PERCENT);

  // STAGE 2: inner pair fades 100% -> 30%, while centre fades 30% -> 0%.
  for (int i = 0; i <= FADE_STEPS; ++i) {
    int inner = FULL - ((FULL - THIRTY_PERCENT) * i / FADE_STEPS);
    int centre = THIRTY_PERCENT - (THIRTY_PERCENT * i / FADE_STEPS);
    writePair(LED_INNER_LEFT, LED_INNER_RIGHT, inner);
    analogWrite(LED_CENTRE, centre);
    delay(STEP_DELAY_MS);
  }
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, THIRTY_PERCENT);
  analogWrite(LED_CENTRE, 0);

  // STAGE 3: outer pair rises to 100%; inner pair fades 30% -> 0%.
  for (int i = 0; i <= FADE_STEPS; ++i) {
    int outer = FULL * i / FADE_STEPS;
    int inner = THIRTY_PERCENT - (THIRTY_PERCENT * i / FADE_STEPS);
    writePair(LED_LEFT, LED_RIGHT, outer);
    writePair(LED_INNER_LEFT, LED_INNER_RIGHT, inner);
    delay(STEP_DELAY_MS);
  }
  writePair(LED_LEFT, LED_RIGHT, FULL);
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, 0);

  // Outer pair fades completely out before the next cycle begins.
  for (int b = FULL; b >= 0; b -= 3) {
    writePair(LED_LEFT, LED_RIGHT, b);
    delay(STEP_DELAY_MS);
  }
  writePair(LED_LEFT, LED_RIGHT, 0);
}
