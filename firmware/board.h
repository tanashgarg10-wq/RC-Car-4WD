#pragma once
#include "drive.h"
#include <Arduino.h>
namespace board {
// Proposed wiring for a classic 5 V Nano. Match the pins to the harness.
constexpr int rx = 2, unusedTx = 3, radioBaud = 9600;
constexpr int ena = 9, enb = 10, in1 = 4, in2 = 5, in3 = 6, in4 = 7;
constexpr bool reverseLeft = false, reverseRight = false;
inline void begin() {
  digitalWrite(ena, LOW);
  digitalWrite(enb, LOW);
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
}
inline void side(int en, int a, int b, int v) {
  if (!v)
    analogWrite(en, 0);
  digitalWrite(a, v > 0 ? HIGH : LOW);
  digitalWrite(b, v < 0 ? HIGH : LOW);
  if (v)
    analogWrite(en, rc::magnitude(v));
}
inline void apply(rc::Pair p) {
  side(ena, in1, in2, reverseLeft ? -p.left : p.left);
  side(enb, in3, in4, reverseRight ? -p.right : p.right);
}
} // namespace board
