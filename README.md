# Arduino Health Monitoring System 🩺💻

This project is a **professional Arduino-based health monitoring system** that measures **heart rate, SpO2, and body temperature** using:

- 🫀 **MAX30100 Pulse Oximeter** for heart rate and SpO2
- 🌡️ **DS18B20 Waterproof Temperature Sensor**
- 🖥️ **OLED Display (128x64)**
- ☁️ **Firebase Realtime Database** for cloud storage

## Features ✨

- Real-time monitoring of heart rate and SpO2
- Temperature measurement using DS18B20
- Data displayed on OLED screen
- Upload readings to Firebase Realtime Database
- Wi-Fi connectivity with NTP time synchronization
- Heartbeat detection callback for alerting

## Hardware Requirements 🛠️

- Arduino-compatible board (ESP32 recommended)
- MAX30100 sensor
- DS18B20 temperature sensor
- OLED display (128x64)
- Pull-up resistors for DS18B20
- Wi-Fi network for Firebase connectivity

## Software Requirements 💾

- Arduino IDE
- Libraries:
  - MAX30100_PulseOximeter
  - DallasTemperature
  - OneWire
  - Adafruit_GFX
  - Adafruit_SSD1306
  - FirebaseESP32
  - LittleFS

## Setup ⚙️

1. Replace the following placeholders in the code with your credentials:

```cpp
#define WIFI_SSID "REPLACE_WITH_YOUR_SSID"
#define WIFI_PASSWORD "REPLACE_WITH_YOUR_PASSWORD"
#define API_KEY "YOUR_FIREBASE_API_KEY"
#define USER_EMAIL "YOUR_USER_EMAIL"
#define USER_PASSWORD "YOUR_PASSWORD"
#define DATABASE_URL "YOUR_DATABASE_URL"
```

2. Connect the sensors and OLED display to the pins defined in `Pins.h`.

3. Upload the sketch to your Arduino board.

4. Open Serial Monitor to see live readings.

## Usage 🏃‍♂️

- The OLED will display **Heart rate, SpO2, and Body Temperature**.
- Firebase database will be updated every 30 seconds with the latest readings.
- The `onBeatDetected()` callback prints a message whenever a heartbeat is detected.

## License 📄

This project is licensed under the MIT License. See the LICENSE file for details.
