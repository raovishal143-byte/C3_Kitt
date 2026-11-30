/*
  KITT outside-inward overlapping fade — ESP32-C3 Super Mini

  Existing wiring, left to right:
    GPIO1  = Left outer LED
    GPIO10 = Inner-left LED
    GPIO21 = Centre LED
    GPIO0  = Inner-right LED
    GPIO3  = Right outer LED

  Sequence:
    Stage 1: Outer pair fades 100% -> 30%.
    Stage 2: Inner pair fades 0% -> 100%, while outer pair fades 30% -> 0%.
    Stage 3: Centre fades 0% -> 100%, while inner pair fades 30% -> 0%.
    Stage 4: Centre fades 100% -> 0%, then repeat.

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
constexpr uint16_t STEP_DELAY_MS = 6;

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

  // STAGE 1: outer pair fades from 100% to 30%.
  for (int b = FULL; b >= THIRTY_PERCENT; b -= 3) {
    writePair(LED_LEFT, LED_RIGHT, b);
    delay(STEP_DELAY_MS);
  }
  writePair(LED_LEFT, LED_RIGHT, THIRTY_PERCENT);

  // STAGE 2: inner pair rises 0% -> 100%, outer pair fades 30% -> 0%.
  for (int i = 0; i <= FADE_STEPS; ++i) {
    int inner = FULL * i / FADE_STEPS;
    int outer = THIRTY_PERCENT - (THIRTY_PERCENT * i / FADE_STEPS);
    writePair(LED_INNER_LEFT, LED_INNER_RIGHT, inner);
    writePair(LED_LEFT, LED_RIGHT, outer);
    delay(STEP_DELAY_MS);
  }
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, FULL);
  writePair(LED_LEFT, LED_RIGHT, 0);

  // STAGE 3: centre rises 0% -> 100%, inner pair fades 30% -> 0%.
  // First bring the inner pair to 30% so the handoff is continuous.
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, THIRTY_PERCENT);
  for (int i = 0; i <= FADE_STEPS; ++i) {
    int centre = FULL * i / FADE_STEPS;
    int inner = THIRTY_PERCENT - (THIRTY_PERCENT * i / FADE_STEPS);
    analogWrite(LED_CENTRE, centre);
    writePair(LED_INNER_LEFT, LED_INNER_RIGHT, inner);
    delay(STEP_DELAY_MS);
  }
  analogWrite(LED_CENTRE, FULL);
  writePair(LED_INNER_LEFT, LED_INNER_RIGHT, 0);

  // Centre fades completely out before the next outside-in cycle.
  for (int b = FULL; b >= 0; b -= 3) {
    analogWrite(LED_CENTRE, b);
    delay(STEP_DELAY_MS);
  }
  analogWrite(LED_CENTRE, 0);
}
