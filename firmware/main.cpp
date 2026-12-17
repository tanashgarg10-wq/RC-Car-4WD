#include "board.h"
#include "protocol.h"
#include <SoftwareSerial.h>

#ifndef ENABLE_MOTORS
#define ENABLE_MOTORS 0
#endif
SoftwareSerial radio(board::rx, board::unusedTx);
rc::Drive car;
rc::Receiver receiver;
uint32_t reportAt = 0;
uint16_t rejected = 0;
void setup() {
  board::begin();
  board::apply({0, 0});
  Serial.begin(115200);
  radio.begin(board::radioBaud);
  Serial.println(F("ms,live,state,left_pwm,right_pwm,rejected"));
}
void loop() {
  // Check link expiry before consuming new bytes, even under a continuous
  // stream.
  uint32_t now = millis();
  car.expire(now);
  for (int n = 0; n < 24 && radio.available(); n++) {
    auto event = receiver.feed(char(radio.read()), car, millis());
    if (event == rc::Event::Rejected)
      ++rejected;
    if (event == rc::Event::Stop)
      break;
  }
  now = millis();
  rc::Pair p = car.update(now);
#if ENABLE_MOTORS
  board::apply(p);
#else
  board::apply({0, 0});
#endif
  if (now - reportAt >= 100) {
    reportAt = now;
    Serial.print(now);
    Serial.print(',');
    Serial.print(ENABLE_MOTORS);
    Serial.print(',');
    switch (car.state()) {
    case rc::State::Locked:
      Serial.print(F("LOCKED"));
      break;
    case rc::State::Ready:
      Serial.print(F("READY"));
      break;
    case rc::State::Lost:
      Serial.print(F("LOST"));
      break;
    }
    Serial.print(',');
    Serial.print(p.left);
    Serial.print(',');
    Serial.print(p.right);
    Serial.print(',');
    Serial.println(rejected);
  }
}
