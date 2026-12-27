# Smart Glove for Sign Language Recognition

A glove that reads hand shape and movement from flex sensors and an IMU, and is being developed to recognise a small set of British Sign Language (BSL) signs with machine learning. This is a final-year project, so the scope is isolated signs from a limited vocabulary rather than continuous signing.

## Current status

| Area | Status |
|---|---|
| Parts list and budget (under £100) | Done |
| Flex sensor voltage divider (A0) | Testing; 10 kΩ fixed resistor chosen |
| Flex sensor readings on the other four fingers | Not yet tested |
| IMU (MPU-6050 / GY-521) wiring and tests | Test sketches written; results to be recorded |
| `Word` class (readings and word storage) | In progress |
| CSV output over Serial | Planned; header and row format decided |
| Data collection | Not started |
| Machine learning (k-NN, SVM, Random Forest) | Not started |
| Live recognition | Not started |

## Hardware

- **Board:** Arduino Nano ESP32 (ESP32-S3). Note that its pin numbers are the A0 to A7 labels on the board, not ESP32 GPIO numbers from other boards.
- **Flex sensors (5, one per finger):** generic 2.2 in sensors, each in a voltage divider with a fixed resistor.
- **Fixed resistors:** 10 kΩ selected after testing. A 22 kΩ resistor saturated the ADC on the test sensor, so the bent positions could not be distinguished.
- **IMU:** MPU-6050 on a GY-521 breakout (3-axis accelerometer and 3-axis gyroscope, I²C).
- **Power:** USB for prototyping. A LiPo battery and charger are deferred until the system works.

### Wiring

Flex sensor dividers (one per finger, all from the 3V3 pin to GND):

| Finger | Board pin |
|---|---|
| Thumb | A0 |
| Index | A1 |
| Middle | A2 |
| Ring | A3 |
| Little (pinky) | A6 |

Each divider is: 3V3, then the flex sensor, then a junction going to the ADC pin, then the fixed resistor, then GND.

IMU (MPU-6050 / GY-521):

| MPU-6050 | Board pin |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

Use 3V3, not 5V, for everything. Connect all grounds to a common GND.

## Software

### Sketch layout

The project is a single Arduino sketch. Extra classes go in tabs of the same sketch, so the IDE compiles them together.

```
GloveSketch/
├── GloveSketch.ino   setup() and loop()
├── Word.h            Word class: stores five flex readings and a word
└── ...               further headers as the project grows
```

### Conventions

- Flex readings are raw `analogRead()` values, from 0 to 4095 (12-bit resolution).
- The IMU is read as raw 16-bit values, then converted to g (divide by 16384 at ±2 g) and deg/s (divide by 131 at ±250 deg/s).
- Samples are output as comma-separated lines, with the column order `thumb,index,middle,ring,pinky,word`. The PC saves these to a CSV file.

### Test sketches

- **Flex test:** reads A0 and prints the raw value. Used to confirm the divider output moves when a finger bends.
- **I²C scanner:** lists devices on the bus. The MPU-6050 should appear at 0x68.
- **IMU raw read:** prints acceleration in g and rotation in deg/s, for checking orientation and noise.

## Running the tests

1. Connect one flex sensor to A0 with a 10 kΩ fixed resistor, and check that the value changes clearly between flat and bent.
2. Repeat for A1, A2, A3, and A6, choosing each resistor after measuring that sensor's flat resistance.
3. Connect the IMU and run the I²C scanner. Then run the raw read sketch and check the readings:
   - At rest, one axis reads about ±1 g and the gyroscope reads close to 0 deg/s.
   - Tilting changes the gravity readings. Rotating produces a gyroscope response that returns to zero when you stop.
4. Open the Serial Plotter to watch each channel, and record the flat, bent, and resting values.

## Planned work

1. Finish the `Word` class: store the five readings in `setWord`, add a constructor with safe starting values, and decide how the word is determined.
2. Add CSV output over Serial, with a header row and one row per sample, plus participant and session columns.
3. Build a Python script on the PC to read the serial port and save `signs.csv`.
4. Choose the vocabulary (start with 10 to 20 signs, mixing static handshapes and a few movement signs), checked against SignBSL or BSL Zone.
5. Collect a pilot dataset from one or two people, then expand to more participants across several sessions.
6. Train and compare k-NN and SVM (with Random Forest as a baseline) using leave-one-user-out evaluation.
7. Add live recognition from the PC, and consider porting the trained model to the board later as future work.

## Design decisions

- **Recognition on the PC for the first version.** The board only reads sensors and sends data, which keeps the code on the ESP32 simple and lets the ML work be iterated quickly in Python.
- **Raw ADC values are stored, not voltages.** Raw counts are what the CSV records and the classifier uses. Voltages are only converted for checking the circuit maths.
- **Arrays and structs instead of linked lists.** The data has a fixed shape, and fixed-size storage avoids memory fragmentation on the microcontroller.
- **Breadboard for prototyping.** A custom PCB is considered for the final glove, but only after the circuit is stable.

## Known issues and notes

- The flex sensor resistance varies between sensors, so each finger may need its own fixed resistor and its own calibration.
- The Nano ESP32 ADC does not cover the full 3.3 V range linearly, so readings near the ends of the scale may compress.
- The MPU-6050 has no magnetometer, so yaw will drift over time. The project relies mainly on roll, pitch, and movement.
- Sensor signs depend on how the IMU is mounted on the hand. Recheck the axis directions once the board is fixed to the glove.
- The sign shapes and vocabulary are from memory and must be checked against a current BSL source before use in the dataset.
