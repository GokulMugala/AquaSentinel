# AquaSentinel
### IoT-Based Real-Time Water-Level Monitoring and Flood Detection System

AquaSentinel is an IoT prototype that uses an ultrasonic sensor and a NodeMCU ESP8266 to measure the distance between the sensor and the water surface. The ESP8266 sends the measured distance to a ThingSpeak channel over Wi-Fi, enabling remote monitoring through the ThingSpeak dashboard.

> **Implementation note:** The current Arduino sketch uploads ultrasonic **distance in centimetres** to ThingSpeak Field 1. It does not yet calculate water depth, water level relative to a reference point, flood thresholds, or send alerts. Those are potential enhancements described below.

## Project objectives

- Measure the distance from a fixed sensor position to the water surface.
- Send sensor readings to a cloud channel over Wi-Fi.
- View uploaded readings remotely using the ThingSpeak dashboard.
- Provide a foundation for future water-level thresholds and flood-warning features.

## Features implemented

- HC-SR04 ultrasonic distance measurement.
- NodeMCU ESP8266 Wi-Fi connectivity.
- Upload of distance readings to ThingSpeak Field 1.
- Serial Monitor output for readings and upload status.

## Hardware requirements

| Component | Purpose |
| --- | --- |
| NodeMCU ESP8266 | Reads the sensor and connects to Wi-Fi |
| HC-SR04 ultrasonic sensor | Measures distance to the water surface |
| Jumper wires | Electrical connections |
| Suitable regulated power supply | Powers the circuit |

## Software and services

- Arduino IDE
- ESP8266 board support package for Arduino
- ESP8266WiFi library
- ThingSpeak library
- ThingSpeak account and channel

## Wiring

The pin assignments below are taken from the current `ultrasonic.ino` sketch.

| HC-SR04 pin | NodeMCU ESP8266 |
| --- | --- |
| TRIG | D1 |
| ECHO | D2 |
| GND | GND |
| VCC | Suitable sensor supply (typically 5 V) |

**Important electrical note:** The ESP8266 GPIO pins are 3.3 V logic and are not 5 V tolerant. The HC-SR04 ECHO output may be 5 V; use a suitable voltage divider or level shifter before connecting ECHO to D2. Verify the power and wiring for your exact board and sensor.

## How it works

1. The HC-SR04 is mounted above the water surface and aimed downward.
2. The sketch sends a short trigger pulse and measures the ECHO pulse duration.
3. It converts the pulse duration into distance in centimetres using the speed-of-sound calculation.
4. The ESP8266 prints the reading to the Serial Monitor.
5. The sketch writes the distance to ThingSpeak Field 1 using the configured channel ID and API key.
6. The ThingSpeak dashboard displays the uploaded data for remote viewing.

### System flow

```text
Water surface
     |
     v
HC-SR04 ultrasonic sensor
     |
     v
NodeMCU ESP8266
     |
     | Wi-Fi
     v
ThingSpeak cloud (Field 1: distance in cm)
     |
     v
ThingSpeak dashboard
```

## Setup and configuration

1. Install the Arduino IDE.
2. Install ESP8266 board support and select the correct NodeMCU ESP8266 board.
3. Install the ThingSpeak library.
4. Create a ThingSpeak channel and enable **Field 1**.
5. Open `ultrasonic.ino`.
6. Replace the Wi-Fi and ThingSpeak placeholders with your own credentials:
   - `YOUR_WIFI_SSID`
   - `YOUR_WIFI_PASSWORD`
   - `YOUR_THINGSPEAK_WRITE_API_KEY`
   - `YOUR_CHANNEL_ID`
7. Connect the sensor according to the wiring table, including level shifting on ECHO.
8. Upload the sketch and open the Serial Monitor at **115200 baud**.
9. Confirm that readings appear in the Serial Monitor and that Field 1 updates on the ThingSpeak dashboard.

**Credential security:** Do not commit real Wi-Fi passwords or ThingSpeak API keys to a public repository. Keep them in a local, untracked configuration file or enter them locally before uploading. If real credentials have already been published, rotate the Wi-Fi password and regenerate the ThingSpeak write API key.

## Understanding the measurement

The current sketch measures **distance from the sensor to the water surface**. As the water rises, this distance generally decreases.

To calculate water level, first measure and record the fixed distance from the sensor to a known reference level. Then calculate:

```text
water_level = reference_distance - measured_distance
```

This calculation is not currently implemented in the supplied sketch. Sensor mounting height, calibration, filtering, and safe installation are required for meaningful field measurements.

## Current limitations

- The sketch sends distance, not calibrated water level.
- No flood-risk thresholds or warning notifications are implemented.
- The sketch does not currently handle invalid or timed-out ultrasonic readings explicitly.
- The Wi-Fi connection loop has no reconnection strategy after startup.
- The upload delay in the supplied code is 200 ms; configure the sampling and upload interval to comply with ThingSpeak's current channel update limits and the needs of the deployment.
- A single ultrasonic sensor provides a local measurement and is not, by itself, a complete flood forecasting or public-warning system.

## Future scope

1. **Calibrated water-level calculation:** Add a reference-height setting and convert sensor distance into water level in centimetres or metres.
2. **Configurable alert thresholds:** Define warning, alert, and danger levels based on site-specific hydrological requirements.
3. **Mobile and email notifications:** Send alerts through suitable notification services when thresholds are crossed.
4. **SMS alerts using GSM or cellular connectivity:** Provide an additional alert channel where mobile data access is unreliable.
5. **Improved sensor reliability:** Add timeout handling, invalid-reading detection, filtering, and sensor-fault reporting.
6. **Offline data buffering:** Store readings locally during network outages and upload them when connectivity returns.
7. **Historical analytics:** Store and visualize trends, rates of rise, daily patterns, and threshold events.
8. **Multiple monitoring nodes:** Deploy sensors at several river, canal, reservoir, or bridge locations and compare readings on one dashboard.
9. **Rainfall and weather integration:** Combine water-level observations with rainfall and weather data to support better situational awareness.
10. **Predictive analytics:** Explore statistical or machine-learning models using validated historical datasets to estimate rising-water trends. Predictions should be tested and clearly distinguished from measured values.
11. **Solar power and low-power operation:** Improve suitability for remote installations with battery backup and solar charging.
12. **Automated control integration:** In a separately engineered and safety-validated system, provide monitoring inputs to gate or pump controllers with manual override and fail-safe protection.

## Applications

- Prototype monitoring of rivers, canals, and reservoirs.
- Water-level observation near bridges and culverts.
- Educational IoT and embedded-systems demonstrations.
- Remote monitoring experiments for smart infrastructure.

**Deployment caution:** This prototype is for learning and monitoring. Do not rely on it as the sole flood-warning or life-safety system. Real deployments require site calibration, weatherproofing, redundant sensing, reliable communications, backup power, maintenance, and validation by qualified authorities.

## Repository structure

```text
AquaSentinel/
├── README.md
└── ultrasonic.ino
```

## Conclusion

AquaSentinel demonstrates a basic IoT pipeline: ultrasonic distance measurement, ESP8266 Wi-Fi connectivity, and cloud visualization through ThingSpeak. It provides a starting point for a more complete water-level monitoring solution, with calibration, robust sensing, alerts, and validated analytics identified as future development areas.

## Author

**Gokul Mugala**

## License

No license is currently specified. Add a license file if you intend to define permissions for reuse and distribution.
