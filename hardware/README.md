# Nano and L298N wiring

![Low-voltage reference harness](wiring.svg)

The pin map below is a reconstruction for the firmware in this repository. The original pinout, motor specifications and battery voltage are unknown. Inspect the actual labels with power removed. See the [parts list](BOM.csv).

| Source | Destination | Purpose |
| --- | --- | --- |
| Bluetooth TXD | Nano D2 | SoftwareSerial receive, 9600 baud assumed |
| Nano D3 | Leave open | Reserved SoftwareSerial transmit. The car sends no radio replies. |
| Nano D9 | ENA | Left PWM, remove the ENA jumper |
| Nano D4 / D5 | IN1 / IN2 | Left direction |
| Nano D10 | ENB | Right PWM, remove the ENB jumper |
| Nano D6 / D7 | IN3 / IN4 | Right direction |
| OUT1 / OUT2 | Left front and rear in parallel | One wire pair per motor |
| OUT3 / OUT4 | Right front and rear in parallel | One wire pair per motor |
| Nano D0 / D1 | USB serial interface | Diagnostics at 115200 baud |
| Logic and motor ground | Common return | Keep motor current out of logic wiring |

Add a 10 kΩ pull-down from each enable input to ground to keep both bridges disabled through reset. ENA and ENB jumper removal is essential for PWM control. The regulator jumper on some L298N boards is a separate setting. Verify how that board implements logic supply before wiring it.

### Power and motor checks

1. Match the battery, fuse, accessible disconnect, wire, connectors and driver to the actual motors. Feed the motor rail through the fused disconnect. Use regulated logic power appropriate for the Nano and radio breakout. Prevent backfeeding between USB and an external supply.
2. Each bridge carries the sum of two motor currents. Compare the pair's startup and stall demand against the specific module, its cooling and simultaneous two-channel limits. The L298 has appreciable voltage loss. Select a suitable driver if this combination exceeds the ratings. A software duty cap cannot guarantee a current limit.
3. Use a module with the required flyback protection. Confirm polarity, cooling and the common ground before energising the drive. Keep the car securely supported with the wheels clear.
4. Check the radio breakout voltage. Supply and signal ratings can differ. Only TXD and ground carry data to the Nano. Leave the module RXD unconnected. Do not apply 5 V logic to an unprotected 3.3 V input.
5. If the two wheels on one side oppose each other, isolate power and reverse one motor pair. If both run the wrong way, change the corresponding reversal flag in [board.h](../firmware/board.h). The diagram represents the logical sides as viewed from the driver's perspective.

### Device references

- [Arduino Nano pinout](https://docs.arduino.cc/hardware/nano/)
- [ST L298 electrical limits and application circuits](https://www.st.com/resource/en/datasheet/l298.pdf)
- [HC-05 module reference](https://components101.com/sites/default/files/component_datasheet/HC-05%20Datasheet.pdf) — check the actual breakout or HC-06 variant separately.
