# Smart-Bin 🗑️

A low-cost, touchless waste bin built around an **Arduino Uno R3**, an **HC-SR04 ultrasonic sensor** and an **SG90 micro-servo**. Wave a hand near it and the lid opens; move away and it closes. Designed as a hands-on teaching project for [LIFE-MAC Africa's STEMize programme](https://lifemac.org).

## How it works

1. The HC-SR04 measures distance (5 readings averaged to cut noise).
2. If something stays within **15 cm** for 100 ms, the servo sweeps the lid open smoothly.
3. The lid stays open for about **5 seconds**, and stays open longer while something is still detected (with +5 cm hysteresis so it doesn't flutter).
4. When the area is clear, the lid closes and the servo detaches to reduce jitter.
5. An optional push button (D7) holds the lid open manually.

Threshold, opening angle, delay and smoothing are constants at the top of the sketch.

## Hardware

| Part | Role |
|---|---|
| Arduino Uno R3 | Controller |
| HC-SR04 | Distance sensing |
| SG90 micro-servo | Lid actuator |
| Push button (optional) | Manual override |
| 5 V supply, breadboard, jumper wires, lightweight bin | Everything else |

## Wiring

| Signal | Arduino pin |
|---|---|
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Servo signal | D6 |
| Manual button | D7 (to GND, `INPUT_PULLUP`) |
| VCC / GND | 5 V / GND (common ground) |

![Tinkercad schematic](docs/circuit-schematic.png)

> If the servo causes resets, power it from a separate 5 V supply and join the grounds.

## Run it

1. Wire the circuit as above.
2. Open `smart_bin.ino` in the Arduino IDE (the `Servo` library is built in).
3. Upload to an Uno. Open the Serial Monitor at 9600 baud to watch distance readings.

## Status and limitations

- Designed in Tinkercad and built by me as a teaching project for STEMize.
- No build photos yet.
- Known limits: false detections, modest SG90 torque, power-related resets, and limited durability with a cardboard enclosure.

## Repository contents

- `README.md` — this documentation
- `smart_bin.ino` — Arduino sketch
- `docs/circuit-schematic.png` — Tinkercad circuit schematic

## Ideas for next steps

Fill-level monitoring, a sturdier enclosure, rechargeable power, IoT connectivity.
