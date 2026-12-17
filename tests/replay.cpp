#include "../firmware/drive.h"
#include <stdio.h>
int main() {
  rc::Drive car;
  car.arm(0);
  puts("ms,left_pwm,right_pwm,state");
  for (unsigned t = 0; t <= 1200; t += 10) {
    // Change from a straight line to a pivot. The last command arrives at 800
    // ms.
    if (t <= 800 && t % 50 == 0)
      car.command(t < 300 ? 75 : 0, t < 300 ? 0 : 75, t);
    auto p = car.update(t);
    printf("%u,%d,%d,%s\n", t, p.left, p.right,
           car.state() == rc::State::Lost ? "LOST" : "READY");
  }
}
