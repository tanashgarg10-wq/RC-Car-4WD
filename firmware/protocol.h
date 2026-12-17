#pragma once
#include "drive.h"
#include <stddef.h>
#include <string.h>

namespace rc {
// CRC-8, polynomial 0x07, initial value 0, no reflection or final xor.
inline uint8_t checksum(const char *data) {
  uint8_t c = 0;
  while (*data) {
    c ^= uint8_t(*data++);
    for (int b = 0; b < 8; b++)
      c = (c & 128) ? (c << 1) ^ 7 : c << 1;
  }
  return c;
}
inline int hexDigit(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}
inline bool axis(const char *&p, int &value) {
  bool neg = *p == '-';
  if (neg)
    ++p;
  if (*p < '0' || *p > '9')
    return false;
  value = 0;
  int digits = 0;
  while (*p >= '0' && *p <= '9') {
    if (++digits > 3)
      return false;
    value = value * 10 + (*p++ - '0');
  }
  if (neg)
    value = -value;
  return magnitude(value) <= 100;
}
enum class Event { None, Rejected, Arm, Stop, Drive };
class Receiver {
  char line[24] = {};
  size_t used = 0;
  bool discard = false;
  Event parse(rc::Drive &car, uint32_t now) {
    if (discard || used < 4)
      return Event::Rejected;
    if (line[used - 3] != '*')
      return Event::Rejected;
    int h = hexDigit(line[used - 2]), l = hexDigit(line[used - 1]);
    line[used - 3] = 0;
    if (h < 0 || l < 0 || checksum(line) != h * 16 + l)
      return Event::Rejected;
    if (!strcmp(line, "STOP")) {
      car.stop(now);
      return Event::Stop;
    }
    if (!strcmp(line, "ARM")) {
      car.arm(now);
      return Event::Arm;
    }
    if (strncmp(line, "D,", 2))
      return Event::Rejected;
    const char *p = line + 2;
    int t, s;
    if (!axis(p, t) || *p++ != ',' || !axis(p, s) || *p != 0)
      return Event::Rejected;
    return car.command(t, s, now) ? Event::Drive : Event::Rejected;
  }

public:
  Event feed(char b, rc::Drive &car, uint32_t now) {
    if (b == '\n') {
      Event e = parse(car, now);
      used = 0;
      discard = false;
      return e;
    }
    if (b < 32 || b > 126 || used >= sizeof(line) - 1)
      discard = true;
    else if (!discard)
      line[used++] = b;
    return Event::None;
  }
};
} // namespace rc
