# AI-Thinker-ESP32-CAM-Manual-Tare-SD

A weight measurement system based on the AI-Thinker ESP32-CAM, HX711 load cell amplifier, and microSD card.

The system supports manual tare configuration, configurable weight offsets, load cell calibration, and automatic measurement logging to a CSV file on a microSD card. Measurements can also be monitored in real time through the Serial Monitor.

## Features

* Manual tare configuration
* Configurable calibration factor
* Configurable base weight offset
* Configurable additional weight offset
* Gross and net weight calculation
* Automatic CSV data logging
* microSD card support
* Serial Monitor output
* Configurable measurement interval

## Requirements

### Software

* Arduino IDE 2.x
* ESP32 board package by Espressif Systems
* [HX711_ADC](https://github.com/olkal/HX711_ADC) Library

### Hardware

* AI-Thinker ESP32-CAM
* HX711 load cell amplifier
* 4× Load cells (tested)
* microSD card
* Connecting wires
* ESP32-CAM-MB (programmer and power supply board)

## Hardware Connections

Connect the components according to the following table.

| Component | Pin | ESP32-CAM GPIO | Description |
| :--- | :--- | :---: | :--- |
| USB Programmer | 5V | — | 5V power supply (split via Wago to ESP32 & HX711) |
| USB Programmer | GND | — | Common ground (split via Wago to ESP32 & HX711) |
| USB Programmer | GND | GPIO 0 | Flash mode pin (**disconnect after uploading code**) |
| USB Programmer | TX / RX | GPIO 1 / 3 | Serial communication and code upload |
| HX711 Amplifier | DOUT | GPIO 13 | Data output |
| HX711 Amplifier | SCK | GPIO 4 | Clock signal |
| HX711 Amplifier | VCC | — | Power input (from Wago 5V) |
| HX711 Amplifier | GND | — | Ground (from Wago GND) |
| 4× Load Cells | E+, E-, A+, A- | — | Bridge connections via junction box |

## Installation

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the ESP32 board package by Espressif Systems.
3. Install the [HX711_ADC](https://github.com/olkal/HX711_ADC) Library using the Arduino Library Manager.
4. Clone this repository.
5. Open `AI-Thinker-ESP32-CAM-Manual-Tare-SD.ino`.
6. Select the **AI Thinker ESP32-CAM** board.
7. Select the correct COM port.
8. Connect the hardware according to the wiring table.
9. Compile the project.
10. Upload the firmware to the ESP32-CAM.

## Configuration

The main configuration parameters are defined at the beginning of the source code.

```cpp
constexpr float CALIBRATION_FACTOR = 21271.5f;
constexpr float TARE_OFFSET = 416.07f;

constexpr float BASE_OFFSET_WEIGHT_KG = 1.60f;
constexpr float EXTRA_OFFSET_WEIGHT_KG = 0.00f;

constexpr unsigned long SERIAL_BAUD_RATE = 115200;
constexpr unsigned long STABILIZATION_TIME_MS = 2000;
constexpr unsigned long SAVE_INTERVAL_MS = 1000;
```

### Calibration Factor

```cpp
CALIBRATION_FACTOR
```

Defines the calibration factor used by the HX711 load cell library.

This value depends on the load cell, mechanical setup, and calibration procedure.

### Tare Offset

```cpp
TARE_OFFSET
```

Defines the manual tare offset applied to the raw measurement.

The value is subtracted from the raw load cell reading before calculating the gross weight.

### Base Offset Weight

```cpp
BASE_OFFSET_WEIGHT_KG
```

Defines a fixed weight that is subtracted from the gross weight.

### Extra Offset Weight

```cpp
EXTRA_OFFSET_WEIGHT_KG
```

Defines an additional configurable weight offset.

### Serial Baud Rate

```cpp
SERIAL_BAUD_RATE
```

Defines the communication speed used by the Serial Monitor.

Default:

```text
115200 baud
```

### Stabilization Time

```cpp
STABILIZATION_TIME_MS
```

Defines the stabilization time used when initializing the load cell.

### Save Interval

```cpp
SAVE_INTERVAL_MS
```

Defines how often a new measurement is written to the microSD card.

Default:

```text
1000 ms
```

This corresponds to one measurement per second.

## Weight Calculation

The system calculates the weight in two stages.

### Gross Weight

```text
Gross Weight = Raw Weight - Tare Offset
```

### Net Weight

```text
Net Weight = Gross Weight - Base Offset Weight - Extra Offset Weight
```

The resulting values are stored in kilograms.

## microSD Card

The system uses the ESP32-CAM microSD interface through `SD_MMC`.

When the system starts, it:

1. Initializes the microSD card.
2. Checks whether `data.csv` exists.
3. Creates the file if it does not exist.
4. Adds the CSV header.
5. Appends new measurements during operation.

### File

```text
/data.csv
```

### CSV Format

The file uses semicolon-separated values.

```text
Measurement;Timestamp_ms;Gross_Weight_kg;Net_Weight_kg
```

Example:

```text
1;1250;12.45;10.85
2;2250;12.46;10.86
3;3250;12.44;10.84
```

| Column            | Description                                   |
| ----------------- | --------------------------------------------- |
| `Measurement`     | Measurement sequence number                   |
| `Timestamp_ms`    | Time since the ESP32 started, in milliseconds |
| `Gross_Weight_kg` | Calculated gross weight                       |
| `Net_Weight_kg`   | Calculated net weight                         |

## Serial Monitor

The system outputs the current measurement to the Serial Monitor.

Example:

```text
--- SYSTEM START ---
SD card initialized successfully.
LOG [#1] Time: 1250 ms | Gross Weight: 12.45 kg | Net Weight: 10.85 kg
LOG [#2] Time: 2250 ms | Gross Weight: 12.46 kg | Net Weight: 10.86 kg
```

Use the following Serial Monitor configuration:

```text
Baud Rate: 115200
```

## Status LED

The status LED is connected to:

```text
GPIO 33
```

The LED is initialized when the system starts.

If the microSD card cannot be mounted, the LED enters a continuous blinking state.

## Project Structure

```text
AI-Thinker-ESP32-CAM-Manual-Tare-SD/
│
├── AI-Thinker-ESP32-CAM-Manual-Tare-SD.ino
├── README.md
└── .gitignore
```
