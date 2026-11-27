<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0077B6,50:00B4D8,100:90E0EF&height=190&section=header&text=AquaSentinel&fontSize=48&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=Smart%20IoT%20Water-Level%20Monitoring&descAlignY=60&descSize=18" width="100%" alt="AquaSentinel animated wave banner" />

<a href="https://github.com/GokulMugala/AquaSentinel">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&pause=1100&color=00A6C8&center=true&vCenter=true&width=720&lines=Measure+water-level+distance+with+ultrasonic+sensing;Send+readings+to+ThingSpeak+over+Wi-Fi;Build+towards+smarter+flood+monitoring" alt="Animated AquaSentinel project tagline" />
</a>

<p>
  <img src="https://img.shields.io/badge/Platform-ESP8266-0077B6?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP8266" />
  <img src="https://img.shields.io/badge/Firmware-Arduino%20C%2B%2B-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino" />
  <img src="https://img.shields.io/badge/Cloud-ThingSpeak-orange?style=for-the-badge" alt="ThingSpeak" />
  <img src="https://img.shields.io/badge/License-MIT-green?style=for-the-badge" alt="MIT License" />
</p>

### IoT-Based Real-Time Water-Level Monitoring and Flood Detection Prototype

</div>

[![Platform](https://img.shields.io/badge/platform-ESP8266-blue)](https://www.espressif.com/en/products/socs/esp8266)
[![IDE](https://img.shields.io/badge/IDE-Arduino-00979D)](https://www.arduino.cc/en/software)
[![Cloud](https://img.shields.io/badge/cloud-ThingSpeak-orange)](https://thingspeak.com/)

AquaSentinel is an Internet of Things (IoT) prototype for remotely observing water-level changes. An HC-SR04 ultrasonic sensor measures the distance to the water surface, a NodeMCU ESP8266 processes the reading, and Wi-Fi is used to publish the measurement to ThingSpeak.

> **What the current version does:** measures sensor-to-water distance in centimetres and uploads it to ThingSpeak Field 1. Calibrated water height, flood classification, prediction, and alert delivery are future enhancements—not implemented features.

## Contents

- [Features](#features)
- [Hardware](#hardware)
- [Software](#software)
- [Wiring](#wiring)
- [System architecture](#system-architecture)
- [Getting started](#getting-started)
- [Cloud dashboard](#cloud-dashboard)
- [Measurement notes](#measurement-notes)
- [Repository structure](#repository-structure)
- [Limitations and safety](#limitations-and-safety)
- [Roadmap](#roadmap)
- [Contributing](#contributing)
- [Security](#security)
- [License](#license)
- [Author](#author)

## Features

- Ultrasonic distance measurement using the HC-SR04.
- Wi-Fi connectivity using the ESP8266.
- Cloud data publishing to ThingSpeak Field 1.
- Serial Monitor diagnostics.
- Echo timeout handling to skip missing sensor readings.
- Wi-Fi reconnection attempts.
- Local secrets configuration excluded from version control.

## Hardware

| Component | Purpose |
| --- | --- |
| NodeMCU ESP8266 | Microcontroller and Wi-Fi connectivity |
| HC-SR04 ultrasonic sensor | Measures distance to the water surface |
| Jumper wires | Circuit connections |
| Regulated power supply | Powers the board and sensor |

## Software

- Arduino IDE
- ESP8266 Arduino Core / board support
- ESP8266WiFi library (included with the ESP8266 core)
- ThingSpeak Arduino library
- ThingSpeak account and channel

## Wiring

The pin assignments used by the sketch are:

| HC-SR04 | NodeMCU ESP8266 |
| --- | --- |
| TRIG | D1 |
| ECHO | D2 (through a voltage divider or logic-level shifter) |
| GND | GND |
| VCC | Appropriate sensor supply, typically 5 V |

**Electrical safety:** ESP8266 GPIO pins are 3.3 V tolerant and must not receive the HC-SR04's possible 5 V ECHO signal directly. Use a correctly sized voltage divider or a logic-level shifter. Confirm the pinout and supply requirements for your exact hardware.

## How AquaSentinel works

<div align="center">

```mermaid
flowchart LR
    A(["01 · SENSE<br/>HC-SR04 reads<br/>surface distance"])
    B(["02 · PROCESS<br/>NodeMCU ESP8266<br/>measures the echo"])
    C(["03 · SEND<br/>Wi-Fi publishes<br/>the reading"])
    D(["04 · OBSERVE<br/>ThingSpeak plots<br/>distance in cm"])

    A --> B --> C --> D
    D -. "next reading · repeat" .-> A

    classDef stage fill:#f4fbfd,stroke:#168aad,stroke-width:1.5px,color:#12343b
    class A,B,C,D stage
    linkStyle 0,1,2 stroke:#168aad,stroke-width:2px
    linkStyle 3 stroke:#52b6a8,stroke-width:1.5px,stroke-dasharray:5 5
```

</div>

The cycle keeps running: the sensor takes another reading, the ESP8266 sends it over Wi-Fi, and the latest measurement appears on the ThingSpeak dashboard.

**Current data:** distance from the sensor to the water surface, in centimetres. Calibrated water height, flood thresholds, and alerts are not implemented yet.

## Getting started

### 1. Prepare the ThingSpeak channel

1. Sign in to [ThingSpeak](https://thingspeak.com/).
2. Create a channel.
3. Enable **Field 1** and give it a descriptive name such as `Distance_cm`.
4. Save the channel and note its Channel ID and **Write API Key**.

### 2. Configure credentials locally

1. Install the Arduino IDE and the ESP8266 board package.
2. Install the ThingSpeak library using Arduino IDE Library Manager.
3. In the project folder, copy `secrets.example.h` and name the copy `secrets.h`.
4. Edit `secrets.h` and enter your own Wi-Fi SSID, Wi-Fi password, ThingSpeak Channel ID, and ThingSpeak Write API Key.
5. Keep `secrets.h` private. It is excluded by `.gitignore`; do not force-add it to Git.

Example local configuration:

```cpp
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define THINGSPEAK_CHANNEL_ID 123456UL
#define THINGSPEAK_WRITE_API_KEY "YOUR_THINGSPEAK_WRITE_API_KEY"
```

### 3. Upload the firmware

1. Connect the NodeMCU and HC-SR04 using the wiring table.
2. Open `ultrasonic.ino` in Arduino IDE.
3. Select the matching ESP8266 board and serial port.
4. Compile and upload the sketch.
5. Open Serial Monitor at **115200 baud**.
6. Check that distance readings appear and that ThingSpeak reports a successful update.

The firmware currently uploads at a 20-second interval. Check the current ThingSpeak plan limits before changing this interval.

## Cloud dashboard

ThingSpeak displays the readings uploaded to Field 1. Configure the field label as `Distance_cm` so that the chart is not mistaken for calibrated water depth.

## Measurement notes

The sensor reports the distance between its face and the water surface. As the water rises, this distance generally decreases.

A calibrated water height can be calculated only after measuring the fixed distance from the sensor to a chosen reference level:

```text
water_height = reference_distance - measured_distance
```

That reference-based calculation is not part of the current firmware. Installation geometry, calibration, filtering, and sensor placement must be validated at the deployment site.

## Repository structure

```text
AquaSentinel/
├── .gitignore
├── README.md
├── secrets.example.h
└── ultrasonic.ino
```

Create `secrets.h` locally from the example file. It should never be committed.

## Limitations and safety

- This version measures distance; it does not yet calculate calibrated water level.
- No flood thresholds, SMS/push alerts, or flood prediction are implemented.
- An ultrasonic sensor can produce invalid readings due to surface movement, condensation, obstructions, mounting angle, or environmental conditions.
- This prototype is not a certified flood-warning or life-safety system.
- Field deployment needs weatherproofing, stable mounting, calibration, maintenance, reliable communications, backup power, and independent validation.
- Do not use this device as the sole basis for evacuation or other emergency decisions.

## Roadmap

Potential community contributions and future development:

- [ ] Calibrate sensor distance into water height using a configurable reference point.
- [ ] Add robust filtering, outlier rejection, and sensor fault reporting.
- [ ] Add configurable warning and danger thresholds.
- [ ] Integrate mobile, email, or SMS notifications.
- [ ] Buffer measurements during network outages and retry uploads safely.
- [ ] Add historical trend charts and rate-of-rise analysis.
- [ ] Support multiple sensor nodes and location-aware dashboards.
- [ ] Integrate rainfall and weather observations.
- [ ] Evaluate predictive models using quality-checked historical data.
- [ ] Explore solar power, battery monitoring, and low-power operation.
- [ ] Investigate safety-engineered control integration with manual override and fail-safe design.

## Contributing

Contributions are welcome.

1. Fork the repository.
2. Create a focused feature branch.
3. Keep credentials, private keys, and personal network details out of commits.
4. Test changes on hardware where possible and document the board, sensor, and test conditions.
5. Open a pull request describing the change, test evidence, and any hardware or wiring impact.

For bug reports, include the board model, sensor setup, Arduino/ESP8266 core versions, relevant Serial Monitor output, and steps to reproduce. Remove credentials and other sensitive information before posting logs.

## Security

**Never publish Wi-Fi passwords, ThingSpeak API keys, or other credentials.**

- Store local credentials in `secrets.h`, which is ignored by Git.
- Commit only `secrets.example.h` with placeholder values.
- If a credential has ever been committed or shared publicly, treat it as compromised: change the Wi-Fi password and regenerate/revoke the ThingSpeak Write API Key.
- Removing a secret from the latest file does not erase it from Git history. Rotate exposed credentials first; consider history cleanup if needed.

## License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for the full license text.

## Author

**Gokul Mugala**

- GitHub: [@GokulMugala](https://github.com/GokulMugala)
- Repository: [AquaSentinel](https://github.com/GokulMugala/AquaSentinel)
