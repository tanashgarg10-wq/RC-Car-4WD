#include "../firmware/board.h"
// One short forward pulse per USB request. Never energise at boot.
bool active = false;
uint32_t start = 0;
void setup() {
  board::begin();
  board::apply({0, 0});
  Serial.begin(115200);
  Serial.println(F("Raise the wheels. L or R pulses one side. X cancels."));
}
void loop() {
  uint32_t now = millis();
  if (active && now - start >= 180) {
    board::apply({0, 0});
    active = false;
  }
  if (!Serial.available())
    return;
  int key = Serial.read();
  if (key == 'X') {
    board::apply({0, 0});
    active = false;
    return;
  }
  if (!active && (key == 'L' || key == 'R')) {
    board::apply(key == 'L' ? rc::Pair{65, 0} : rc::Pair{0, 65});
    start = now;
    active = true;
  }
}
