# Command link and differential drive

The Android app sends one ASCII frame roughly every 50 ms through a paired Bluetooth Classic serial module. The Nano receives on D2 at 9600 baud, 8N1. Set the receiver baud in [board.h](../firmware/board.h) to the actual module data rate. USB serial is a separate 115200-baud diagnostics stream.

## Frames

Append an asterisk, two uppercase hex digits and LF to each payload. Compute CRC-8 over the ASCII payload only, with polynomial 0x07, initial 0, no reflection and final XOR 0. The check value for 123456789 is F4. The receiver rejects CR, binary bytes, oversized lines and commands outside the valid range. A checksum detects accidental corruption. It provides no authentication or replay protection.

| Frame before LF | Effect |
| --- | --- |
| `ARM*2F` | Clear targets and enter READY at neutral |
| `D,0,0*42` | Immediately drop the PWM requests while remaining armed |
| `D,60,0*DE` | Forward at 60% of the configured command range |
| `D,80,40*82` | Right arc with outputs approaching +160 and +53 |
| `D,0,75*29` | Right pivot with outputs approaching +120 and −120 |
| `STOP*66` | Clear both requests and lock until the next ARM |

Each drive axis accepts a signed integer from −100 to +100. Positive throttle means forward. Positive steering requests clockwise rotation viewed from above, including while reversing. The app uses a circular joystick. The firmware accepts the full rectangular input domain for other compatible transmitters.

## Mixing

Compute the left demand as throttle plus steering and the right demand as throttle minus steering. Divide both by the largest of 100 and their absolute magnitudes, then multiply by the duty ceiling of 160. The implementation multiplies in 32 bits before dividing to preserve precision on the AVR.

For 80 throttle and 40 steering the raw demands are 120 and 40. Normalising by 120 preserves the 3:1 ratio to within one PWM count. Clipping each side independently would distort the turn. This is an open-loop duty command. Wheel speed and turn radius depend on motor load, battery voltage, grip and suspension travel.

## Link loss and reversal

```mermaid
stateDiagram-v2
    [*] --> LOCKED
    LOCKED --> READY: ARM at neutral
    READY --> READY: Valid drive refresh
    READY --> LOST: 300 ms without refresh
    LOST --> READY: Explicit ARM
    READY --> LOCKED: STOP
    LOST --> LOCKED: STOP
```

Every 10 ms the firmware changes each request by at most eight counts. A direction change ramps the channel to zero and waits at least 80 ms before driving the other way. Neutral, STOP and expiry bypass the ramp. The outputs coast. Physical stopping distance and link latency have not been measured.

The receiver checks expiry before accepting a new command. Invalid frames never extend the lease. A late drive frame cannot restart a timed-out receiver. Timing uses the Nano's unsigned millisecond counter. A blocked processor or buffered transport can affect real timing.

## Telemetry

USB emits a CSV header followed by rows every 100 ms. Fields are uptime in milliseconds, live output flag, receiver state, signed left and right PWM requests, and a 16-bit rejected-frame counter. When live is zero, PWM requests are calculated for inspection and both enables remain off.
