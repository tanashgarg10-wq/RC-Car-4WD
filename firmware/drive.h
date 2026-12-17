#pragma once
#include <stdint.h>

namespace rc {
constexpr uint16_t timeoutMs = 300, tickMs = 10, dwellMs = 80;
constexpr int maxDuty = 160, rampStep = 8;
static_assert(maxDuty > 0 && maxDuty <= 255 && rampStep > 0, "PWM range");
struct Pair {
  int left, right;
};
inline int magnitude(int v) { return v < 0 ? -v : v; }
inline int clamp(int v) { return v < -100 ? -100 : v > 100 ? 100 : v; }

// Positive steering turns right. A shared divisor preserves the turn radius.
inline Pair mix(int throttle, int turn) {
  int t = clamp(throttle), s = clamp(turn), l = t + s, r = t - s;
  int scale = magnitude(l) > magnitude(r) ? magnitude(l) : magnitude(r);
  if (scale < 100)
    scale = 100;
  // 200 * 255 can overflow a signed 16-bit int on the Nano.
  return {int(int32_t(l) * maxDuty / scale), int(int32_t(r) * maxDuty / scale)};
}

class Channel {
  int value = 0, lastDirection = 0;
  uint32_t zeroAt = 0;

public:
  void coast(uint32_t now) {
    if (value != 0)
      zeroAt = now;
    value = 0;
  }
  int step(int target, uint32_t now) {
    int direction = (target > 0) - (target < 0);
    if (direction != 0 && direction != lastDirection && lastDirection != 0) {
      if (value != 0)
        target = 0;
      else if (now - zeroAt < dwellMs)
        return 0;
    }
    int diff = target - value;
    if (diff > rampStep)
      diff = rampStep;
    if (diff < -rampStep)
      diff = -rampStep;
    if (value && value + diff == 0)
      zeroAt = now;
    value += diff;
    if (value)
      lastDirection = value > 0 ? 1 : -1;
    return value;
  }
};

enum class State { Locked, Ready, Lost };
class Drive {
  Channel left, right;
  Pair demand{0, 0}, actual{0, 0};
  uint32_t lastPacket = 0, lastTick = 0;
  State mode = State::Locked;
  void coast(uint32_t now) {
    demand = actual = {0, 0};
    left.coast(now);
    right.coast(now);
    lastTick = now;
  }

public:
  State state() const { return mode; }
  void stop(uint32_t now) {
    coast(now);
    mode = State::Locked;
  }
  void arm(uint32_t now) {
    coast(now);
    lastPacket = now;
    mode = State::Ready;
  }
  void expire(uint32_t now) {
    if (mode == State::Ready && now - lastPacket >= timeoutMs) {
      coast(now);
      mode = State::Lost;
    }
  }
  bool command(int throttle, int turn, uint32_t now) {
    expire(now);
    if (mode != State::Ready || throttle < -100 || throttle > 100 ||
        turn < -100 || turn > 100)
      return false;
    lastPacket = now;
    if (!throttle && !turn)
      coast(now);
    else
      demand = mix(throttle, turn);
    return true;
  }
  Pair update(uint32_t now) {
    expire(now);
    if (mode == State::Ready && now - lastTick >= tickMs) {
      lastTick = now;
      actual = {left.step(demand.left, now), right.step(demand.right, now)};
    }
    return actual;
  }
};
} // namespace rc
