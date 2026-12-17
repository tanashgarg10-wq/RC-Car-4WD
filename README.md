# 4WD RC Car

**Bluetooth differential drive on an Arduino Nano**  
Four driven wheels · Suspension chassis · L298N dual H-bridge · Android remote

![CAD reconstruction of the four-wheel-drive car and electronics deck](docs/chassis.jpg)

*Concept render of the reconstructed chassis. The original car was built in January 2025.*

[Controller](firmware/main.cpp) · [Android remote](android/) · [Circuit and wiring](hardware/) · [Printable parts](cad/) · [Tests](tests/)

## How it turns

The car steers by changing the relative speed commands on its left and right sides. A gentle right turn sends more power to the left wheels. A tight pivot drives the two sides in opposite directions. The suspension lets each corner move over uneven ground.

The original build used an Arduino Nano, Bluetooth phone control and an L298N driver. This repository provides an AI-assisted reconstruction of the firmware, a new Android remote and a proposed wiring and CAD layout. The exact radio variant, motor ratings, battery, pin assignments and dimensions still need confirmation on the car.

## What happens when the phone disconnects?

The receiver starts locked. After an explicit ARM frame it expects a valid command at least once every 300 ms. If the stream stops, both PWM requests go to zero and the receiver requires a fresh ARM. The wheels can coast after power is removed.

![Simulated motor outputs during a pivot and loss of radio commands](docs/replay.svg)

In this [software replay](tests/simulated.csv) the car starts straight, then receives a pivot request at 300 ms. The right channel ramps down, holds zero for 80 ms and reverses. The final drive packet arrives at 800 ms. At 1,100 ms the receiver enters LOST. The chart describes software commands. Actual vehicle speed requires a physical test.

## Control stack

| Layer | Implementation |
| --- | --- |
| [Phone](android/Remote.java) | Touch joystick with centre-start, release-to-neutral and a STOP button |
| [Bluetooth link](firmware/protocol.h) | Classic serial, bounded ASCII frames, CRC-8, explicit arming and timeout |
| [Motion](firmware/drive.h) | Proportional mixing, shared normalisation, independent PWM ramps and reversal dwell |
| [Hardware](firmware/board.h) | One channel per side, separate PWM enables and direction pins |
| [Diagnostics](tests/) | USB telemetry, receiver-only check and a short individual wheel-pair test |

The controller runs open loop. It has no wheel encoders. [Protocol and control maths](docs/protocol.md) explains how a command becomes a pair of signed PWM requests.

## Start with the wheels stationary

Install PlatformIO in a Python environment. The default build selects the monitor firmware, which calculates commands with both motor enables held low.

```sh
python -m pip install platformio
pio run
pio run -e monitor -t upload
pio device monitor -b 115200
```

Disconnect traction power before uploading. Follow the [bench checklist](tests/README.md) before enabling movement. Choose the classic Nano bootloader matching the actual board if uploading fails.

| Environment | Purpose | Motor output |
| --- | --- | --- |
| `monitor` | Inspect mixed commands over USB | Disabled |
| `radio_test` | Inspect Bluetooth packet acceptance | Disabled |
| `wheel_test` | Check one side at a time with raised wheels | Short USB-triggered pulse |
| `drive` | Operate from a paired Android phone | Enabled after ARM and valid commands |

## Hardware and fabrication

![Nano, Bluetooth and dual-bridge wiring plan](hardware/wiring.svg)

The [wiring guide](hardware/README.md) covers driver jumpers, direction checks and current limits. Confirm that each channel can carry the combined current of both motors before connecting the pack. [Parts list](hardware/BOM.csv) · [Parametric chassis](cad/car.scad) · [Electronics deck](cad/deck.stl) · [Mounting strap](cad/strap.stl)

## Verification

All four Nano targets compiled locally. The desktop test sweeps 40,401 input pairs. Both printable meshes passed closed-volume checks. The [automated workflow](.github/workflows/verify.yml) also compiles the Android app, checks its test signature and passes Java-generated frames through the C++ receiver. Physical fit, radio range, current draw and stopping distance remain unverified.

[License](LICENSE)
