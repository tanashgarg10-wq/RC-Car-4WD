#include "../firmware/board.h"
#include "../firmware/protocol.h"
#include <SoftwareSerial.h>
SoftwareSerial radio(board::rx, board::unusedTx);
rc::Drive drive;
rc::Receiver rx;
void setup() {
  board::begin();
  board::apply({0, 0});
  Serial.begin(115200);
  radio.begin(board::radioBaud);
  Serial.println(F("RX diagnostic | motors disabled"));
}
void loop() {
  drive.expire(millis());
  if (!radio.available())
    return;
  auto event = rx.feed(char(radio.read()), drive, millis());
  switch (event) {
  case rc::Event::Arm:
    Serial.println(F("ARM"));
    break;
  case rc::Event::Stop:
    Serial.println(F("STOP"));
    break;
  case rc::Event::Drive:
    Serial.println(F("VALID DRIVE"));
    break;
  case rc::Event::Rejected:
    Serial.println(F("REJECTED"));
    break;
  default:
    break;
  }
}
