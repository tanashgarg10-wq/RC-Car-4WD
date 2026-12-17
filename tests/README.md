# Verification and bench tests

## Desktop checks

From the repository root, use a C++11 compiler and JDK 17. No Arduino libraries are needed for the host tests.

```sh
g++ -std=c++11 -Wall -Wextra -Werror tests/test_drive.cpp -o /tmp/control
/tmp/control
g++ -std=c++11 tests/replay.cpp -o /tmp/replay
/tmp/replay > /tmp/simulated.csv
diff -u tests/simulated.csv /tmp/simulated.csv
javac -d /tmp/rc-java android/Frames.java tests/FrameTest.java
g++ -std=c++11 tests/crosscheck.cpp -o /tmp/crosscheck
java -cp /tmp/rc-java org.example.rc4wd.FrameTest | /tmp/crosscheck
```

| Check | What it exercises |
| --- | --- |
| [Drive tests](test_drive.cpp) | All 201 × 201 command pairs, left/right symmetry, duty bounds, neutral, reversal, invalid packets, timeout and timer wraparound |
| [Replay](replay.cpp) | A straight command followed by a right pivot and lost link. The [CSV](simulated.csv) is generated from the control logic. |
| [Java encoder](FrameTest.java) and [C++ parser](crosscheck.cpp) | 40,403 frames, including ARM and STOP, sent locally through a pipe |
| [Radio diagnostic](radio.cpp) | Prints the accepted event type or REJECTED over USB. Both bridge enables stay low. |
| [Wheel diagnostic](wheels.cpp) | One 180 ms pulse at duty 65 on the side selected over USB. Only use with secured, raised wheels. |

## Commissioning checklist

Prepare an accessible power disconnect. Check the [wiring](../hardware/README.md) and driver ratings before applying power. Run the following stages separately. None of the physical checks has been completed for this reconstruction.

- [ ] **Unpowered checks** — verify motor pairs, ground reference, fuse, pull-downs, ENA/ENB jumpers, driver supply configuration and wheel clearance at full suspension travel.
- [ ] **Radio** — disconnect traction power. Upload radio_test and connect USB at 115200 baud. Pair the phone and select the module. Check ARM, VALID DRIVE and STOP. If every line is rejected, confirm baud, TXD connection, LF framing and CRC.
- [ ] **Monitor** — upload monitor with motors disconnected. Move the stick and check signs. Confirm D9 and D10 remain inactive. Disable Bluetooth while armed and check LOST and zero requests after the last valid drive. A deliberate STOP may leave LOCKED instead.
- [ ] **Direction** — isolate the car from the ground and secure it. Upload wheel_test. Send one uppercase L or R over USB. X interrupts a pulse. If there is no movement, isolate power and inspect the wiring and mechanical load. Avoid holding a stalled motor.
- [ ] **Drive** — after verifying electrical limits, test the drive build with wheels raised. Verify release, STOP, radio loss, current and driver temperature. Evaluate coast distance separately in a clear, controlled area.

Record the firmware commit, pack voltage, motor model, wheel diameter, radio baud, load, peak current and measured stop delay. Do not treat simulated PWM as measured speed or distance.
