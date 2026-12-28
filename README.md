ESP32 Wi-Fi Smart Plant Monitoring and Automatic Irrigation System

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an IoT-based plant monitoring and automatic irrigation system using ESP32 DevKit V1.

A capacitive soil moisture sensor monitors soil conditions, while a DHT22 measures ambient temperature and humidity. The ESP32 uses the sensor readings to control a low-voltage DC water pump through a relay module.

A smartphone-friendly web dashboard allows users to monitor readings, select automatic or manual operation, and control the pump.

The ESP32 creates its own Wi-Fi access point, so no internet connection is required.

Features

- Soil moisture monitoring
- Ambient temperature monitoring
- Relative humidity monitoring
- Automatic irrigation
- Manual pump control
- Adjustable soil moisture threshold
- Pump safety timeout
- Smartphone web dashboard
- Wi-Fi Access Point operation
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
Capacitive soil moisture sensor| 1
DHT22 temperature and humidity sensor| 1
5V relay module| 1
Low-voltage DC water pump| 1
External pump power supply| 1
Tubing and water container| As required
Jumper wires| As required

Circuit Connections

ESP32 to sensors and relay

Component| Pin| ESP32
Soil moisture sensor| AO| GPIO34
Soil moisture sensor| VCC| 3.3V, if supported
Soil moisture sensor| GND| GND
DHT22| DATA| GPIO4
DHT22| VCC| 3.3V
DHT22| GND| GND
Relay module| IN| GPIO26
Relay module| VCC| According to module
Relay module| GND| Common GND

If using a bare four-pin DHT22, connect a 10kΩ pull-up resistor between DATA and 3.3V. Many DHT22 breakout modules already include this resistor.

Pump wiring through relay

- External pump supply positive → Relay COM.
- Relay NO → Pump positive.
- Pump negative → External pump supply negative.
- Relay NC → Not used.

The relay switches the pump's separate low-voltage supply. Never power the pump from an ESP32 GPIO or 3.3V pin.

All grounds must be connected appropriately for the relay module's control interface. Follow the module's isolation and wiring requirements.

Software Requirements

- Arduino IDE
- ESP32 board package
- DHT sensor library by Adafruit
- Adafruit Unified Sensor Library

Install the libraries through Arduino IDE Library Manager.

Wi-Fi Configuration

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1
Controller| ESP32 DevKit V1

How to Use

1. Connect the capacitive soil moisture sensor to GPIO34.
2. Connect the DHT22 data pin to GPIO4.
3. Connect the relay input to GPIO26.
4. Wire the low-voltage DC pump through the relay's COM and NO contacts.
5. Provide a separate suitable power supply for the pump.
6. Install the required Arduino libraries.
7. Calibrate the dry and wet soil readings in the sketch.
8. Select the correct relay active level.
9. Upload the Arduino sketch.
10. Open Serial Monitor at 115200 baud.
11. Connect your smartphone to Rajan_Robotics.
12. Enter password RR123456.
13. Open http://192.168.4.1.
14. Select AUTO or MANUAL mode.
15. Monitor the sensor readings and pump status.

Working Principle

1. The capacitive sensor measures the soil moisture-related analog signal.
2. ESP32 reads the sensor through ADC1 GPIO34.
3. DHT22 measures ambient temperature and relative humidity.
4. The dashboard displays the latest readings.
5. In AUTO mode, the ESP32 compares soil moisture with the configured threshold.
6. When the soil becomes dry, the relay activates the pump.
7. The pump stops when the moisture reaches the stop threshold or the safety timeout expires.
8. In MANUAL mode, the user can command the pump through the dashboard, subject to the safety timeout.

Soil Moisture Calibration

Soil moisture sensor readings vary according to the sensor, soil type, depth and supply voltage.

The sketch contains two calibration variables:

- "DRY_RAW": ADC reading in dry soil.
- "WET_RAW": ADC reading in suitably moist soil.

Record readings from your own sensor and update these values.

The displayed percentage is an approximate calibrated scale, not a laboratory measurement of volumetric water content.

Pump Safety

- A maximum pump runtime is enforced by the firmware.
- If the soil sensor reading is invalid, automatic irrigation is disabled.
- The pump is switched off when the ESP32 starts.
- Use a pump supply rated for its startup current.
- Keep water away from exposed electronics.
- Test the relay and pump with water flow safely contained.
- Do not use this educational prototype as the only protection against flooding or dry-running.

Applications

- Smart gardening
- Indoor plant monitoring
- Small-scale irrigation prototypes
- Smart agriculture demonstrations
- Greenhouse monitoring
- IoT and embedded systems education

Learning Outcomes

- Capacitive soil moisture sensor interfacing
- DHT22 temperature and humidity sensing
- ESP32 ADC measurement
- Relay interfacing
- Automatic irrigation logic
- Hysteresis-based pump control
- Wi-Fi Access Point configuration
- Web dashboard development
- Embedded-system safety and timeout logic

Troubleshooting

Soil moisture percentage is incorrect

- Calibrate "DRY_RAW" and "WET_RAW".
- Check sensor supply voltage.
- Ensure the sensor is inserted consistently into the soil.

DHT22 shows an error

- Check DATA, VCC and GND.
- Add a 10kΩ pull-up resistor if using a bare sensor.
- Confirm the required libraries are installed.

Pump does not start

- Check relay active-level configuration.
- Verify external pump power.
- Check relay COM and NO connections.
- Confirm that the pump has not reached its safety timeout.

Dashboard does not open

- Connect to Rajan_Robotics.
- Open http://192.168.4.1.
- Check the Serial Monitor for the access-point IP.

Project Information

Project Number: 28
Project Name: ESP32 Wi-Fi Smart Plant Monitoring and Automatic Irrigation System
Controller: ESP32 DevKit V1
Sensors: Capacitive Soil Moisture Sensor, DHT22
Relay Control: GPIO26
Soil Moisture ADC: GPIO34
DHT22 DATA: GPIO4
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---

---

Rajan Robotics – Vision to Reality