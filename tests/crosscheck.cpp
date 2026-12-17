// Consume the frames emitted by the Android encoder on a desktop JVM.
#include "../firmware/protocol.h"
#include <cassert>
#include <iostream>
#include <string>
int main() {
  rc::Drive drive;
  rc::Receiver rx;
  std::string line;
  int count = 0;
  while (std::getline(std::cin, line)) {
    for (char c : line)
      rx.feed(c, drive, 0);
    auto e = rx.feed('\n', drive, 0);
    assert(e == (count == 0       ? rc::Event::Arm
                 : count <= 40401 ? rc::Event::Drive
                                  : rc::Event::Stop));
    count++;
  }
  assert(count == 40403 && drive.state() == rc::State::Locked);
  std::cout << "Android-to-Nano protocol check passed\n";
}
