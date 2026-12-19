# Smart Appliance Guardian ⚡

Smart Appliance Guardian is an IoT-based energy monitoring system designed to monitor the electrical parameters of an appliance using an ESP32 and a PZEM-004T V3.0 energy meter.

The system measures voltage, current, power, energy consumption, frequency, and power factor, displaying real-time readings through a Blynk dashboard.

It also incorporates voltage threshold monitoring, sensor diagnostics, and inferred OFF-state detection. When voltage readings are invalid or near zero, the system displays inferred zero values while clearly indicating that they are not actual measurements.

**Key Features**
- Real-time electrical parameter monitoring
- Live Blynk dashboard
- Voltage warning and critical-level detection
- Sensor status and diagnostic messages
- Appliance OFF-state inference
- Cumulative energy tracking

**Hardware & Technologies**
- ESP32 Development Board
- PZEM-004T V3.0
- Arduino IDE (C++)
- Blynk IoT Platform
