# EcoSentinel 360 🌱

A comprehensive IoT environmental monitoring system built on ESP32 with Arduino framework, designed for real-time environmental data collection, analysis, and alerting.

Features

- **Environmental Monitoring**: Temperature, humidity, motion, sound, and light level sensing
- **Real-time Data Processing**: Continuous sensor data collection and analysis
- **WiFi Connectivity**: Seamless wireless data transmission
- **MQTT Integration**: Publish sensor data to MQTT broker for IoT ecosystem integration
- **Web Interface**: Built-in web server for system monitoring and control
- **Alert System**: Configurable thresholds for environmental alerts
- **Modular Architecture**: Easy to extend with additional sensors and functionality
- **Power Management**: Efficient power consumption with deep sleep capabilities

Hardware Requirements

- **ESP32 Development Board** (ESP32 Dev Module, ESP32-WROOM-32, etc.)
- **DHT22 Sensor** for temperature and humidity monitoring
- **Motion Sensor** (PIR) for movement detection
- **Sound Sensor** for audio level monitoring
- **Light Sensor** for ambient light detection
- **Power Supply** (USB or external power)
- **Breadboard and Jumper Wires** for prototyping

Prerequisites

- [PlatformIO](https://platformio.org/) or Arduino IDE
- ESP32 board support package
- WiFi network access
- MQTT broker (optional, for data publishing)

Installation

1. Clone the Repository
bash
git clone (https://github.com/Tovinou/ecosentinel_360.git)
cd ecosentinel_360

2. Install Dependencies
The project uses PlatformIO for dependency management. All required libraries are automatically installed:

- ArduinoJson**: JSON parsing and generation
- PubSubClient**: MQTT client library
- DHT sensor library**: DHT temperature/humidity sensor support
- ESP32Servo**: Servo motor control
- NimBLE-Arduino**: Bluetooth Low Energy support
- AsyncTCP**: Asynchronous TCP library
- ESPAsyncWebServer**: Asynchronous web server

3. Configure WiFi Settings
Edit `src/main.cpp` and update the WiFi credentials:

void setupWiFi() {
    WiFi.begin("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD");
    // ... rest of the function
}

4. Configure MQTT Settings (Optional)
Update the MQTT broker settings in `src/main.cpp`:

void setupMQTT() {
    mqtt.setServer("YOUR_MQTT_BROKER_IP", 1883);
    // ... rest of the function
}

Usage

Building the Project
bash
Using PlatformIO
pio run

Clean build
pio run --target clean

Upload to ESP32
pio run --target upload

Monitor serial output
pio device monitor

Web Interface
Once the device is running and connected to WiFi:
1. Open a web browser
2. Navigate to the ESP32's IP address (displayed in serial monitor)
3. Access the following endpoints:
   - `/` - Main status page
   - `/status` - JSON API for system status

MQTT Topics
The system publishes data to the following MQTT topics:
  `ecosentinel/sensors` - Sensor data updates
  `ecosentinel/control` - Control commands (subscribe)

Data Structure

Sensor Data Format
json
{
  "temperature": 25.6,
  "humidity": 65.2,
  "motion": 0,
  "sound": 45,
  "light": 120,
  "timestamp": 1234567890,
  "state": 0
}

System States
`0` - SYSTEM_IDLE: Normal operation
`1` - SYSTEM_ACTIVE: Motion detected
`2` - SYSTEM_ALERT: Threshold exceeded
`3` - SYSTEM_ERROR: System error

Pin Configuration

| Component | GPIO Pin | Description |
|-----------|----------|-------------|
| DHT22     | GPIO4    | Temperature & Humidity |
| Motion    | GPIO5    | PIR Motion Sensor |
| Sound     | GPIO18   | Sound Level Sensor |
| Light     | GPIO19   | Light Sensor |
| LED       | GPIO2    | Status Indicator |

Project Structure

ecosentinel_360/
├── src/                    # Source code
│   ├── main.cpp           # Main Arduino sketch
│   ├── sensors.cpp        # Sensor management
│   ├── wifi_manager.c     # WiFi connectivity
│   ├── mqtt_client.c      # MQTT communication
│   ├── power_management.c # Power management
│   └── ...                # Other modules
├── include/                # Header files
│   ├── ecosentinel.h      # Main header
│   ├── sensors.h          # Sensor definitions
│   └── ...                # Other headers
├── lib/                    # Custom libraries
├── test/                   # Test files
├── platformio.ini         # PlatformIO configuration
└── README.md              # This file

Testing

Serial Monitor Output
The system provides detailed logging via serial monitor:
EcoSentinel 360 Starting...
WiFi connected
IP address: 192.168.1.100
MQTT connected
Web server started
EcoSentinel 360 initialized successfully
Data published: {"temperature":25.6,"humidity":65.2,"motion":0,"sound":45,"light":120,"timestamp":1234567890,"state":0}

Testing Endpoints
**WiFi**: Check if device connects to your network
**Sensors**: Verify sensor readings in serial monitor
**Web Interface**: Access via browser at device IP
**MQTT**: Monitor published data on MQTT broker

Configuration

Environmental Thresholds
Update thresholds in `include/ecosentinel.h`:
cpp
define TEMP_HIGH_THRESHOLD          30.0f
define HUMIDITY_HIGH_THRESHOLD      80.0f
define BATTERY_LOW_THRESHOLD        3.3f

Data Publishing Interval
Modify the publishing interval in `src/main.cpp`:
if (millis() - lastPublish > 30000) { // Every 30 seconds
    publishData();
    lastPublish = millis();
}

Future Enhancements

- Cloud Integration**: AWS IoT, Azure IoT Hub, or Google Cloud IoT
- Mobile App**: React Native or Flutter mobile application
- Machine Learning**: Predictive maintenance and anomaly detection
- Solar Power**: Solar panel integration for autonomous operation
- Camera Module**: ESP32-CAM integration for visual monitoring
- LoRa Integration**: Long-range communication for remote locations

Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

Acknowledgments

- ESP32 Community** for excellent documentation and examples
- PlatformIO** for the amazing development platform
- Arduino Community** for the robust ecosystem

Support

For support and questions:
Create an issue in this repository
Check the [Wiki](wiki-link) for detailed documentation
Join our [Discord](discord-link) community

Made with ❤️ for a greener, smarter world**
