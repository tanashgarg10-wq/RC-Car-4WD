#include "../firmware/protocol.h"
#include <assert.h>
#include <stdio.h>
using namespace rc;

Event send(Receiver &rx, Drive &car, const char *wire, uint32_t now) {
  Event result = Event::None;
  while (*wire)
    result = rx.feed(*wire++, car, now);
  return result;
}
Event packet(Receiver &rx, Drive &car, const char *msg, uint32_t now) {
  char buf[96];
  snprintf(buf, sizeof(buf), "%s*%02X\n", msg, unsigned(checksum(msg)));
  return send(rx, car, buf, now);
}
void sweep() {
  for (int t = -100; t <= 100; t++)
    for (int s = -100; s <= 100; s++) {
      Pair a = mix(t, s), m = mix(t, -s), r = mix(-t, -s);
      assert(magnitude(a.left) <= maxDuty && magnitude(a.right) <= maxDuty);
      assert(a.left == m.right && a.right == m.left);
      assert(a.left == -r.left && a.right == -r.right);
      if (!s)
        assert(a.left == a.right);
      if (!t)
        assert(a.left == -a.right);
    }
  assert(mix(80, 40).left == 160 && mix(80, 40).right == 53);
}
void watchdog() {
  Drive car;
  Receiver rx;
  assert(packet(rx, car, "D,60,0", 0) == Event::Rejected);
  assert(packet(rx, car, "ARM", 0) == Event::Arm);
  assert(packet(rx, car, "D,60,0", 50) == Event::Drive);
  assert(car.update(60).left == rampStep);
  assert(car.update(349).left > 0);
  assert(car.update(350).left == 0 && car.state() == State::Lost);
  assert(packet(rx, car, "D,60,0", 351) == Event::Rejected);
  assert(packet(rx, car, "ARM", 400) == Event::Arm);
  assert(packet(rx, car, "D,60,0", 401) == Event::Drive);
  assert(packet(rx, car, "STOP", 420) == Event::Stop);
  assert(car.state() == State::Locked && car.update(420).right == 0);
}
void rollover() {
  Drive car;
  uint32_t start = UINT32_MAX - 120;
  car.arm(start);
  car.command(50, 0, start);
  assert(car.update(178).left > 0);
  assert(car.update(179).left == 0 && car.state() == State::Lost);
}
void reverse() {
  Drive car;
  car.arm(0);
  car.command(100, 0, 0);
  for (int t = 10; t <= 100; t += 10)
    assert(car.update(t).left == 8 * t / 10);
  car.command(-80, 0, 100);
  for (int t = 110; t <= 200; t += 10)
    assert(car.update(t).left == 8 * (200 - t) / 10);
  assert(car.update(270).left == 0);
  assert(car.update(280).left == -8);
  car.command(0, 0, 281);
  assert(car.update(281).left == 0);
  car.command(80, 0, 282);
  assert(car.update(300).right == 0);
  assert(car.update(362).right == 8);
}
void corruption() {
  Drive car;
  Receiver rx;
  assert(checksum("123456789") == 0xF4);
  assert(packet(rx, car, "ARM", 0) == Event::Arm);
  const char *bad[] = {"D,101,0",
                       "D,0,-101",
                       "D,1.5,2",
                       "DRIVE",
                       "D,,2",
                       "D,0,1,8",
                       "D,-,2",
                       "ARMx",
                       "D,0001,3",
                       "D,1,",
                       "D,00000000000000000000000000000000,1"};
  for (auto s : bad)
    assert(packet(rx, car, s, 190) == Event::Rejected);
  assert(send(rx, car, "D,100,0*ZZ\n", 280) == Event::Rejected);
  assert(send(rx, car, "D,100,0*00\n", 290) == Event::Rejected);
  assert(!car.command(100, 0, 300) && car.state() == State::Lost);
  assert(packet(rx, car, "ARM", 305) == Event::Arm);
  assert(packet(rx, car, "D,-100,100", 306) == Event::Drive);
  assert(car.update(320).right < 0);
}
int main() {
  sweep();
  watchdog();
  rollover();
  reverse();
  corruption();
  puts("PASS 40401 drive inputs, lockout, rollover, reversal and malformed "
       "frames");
}
