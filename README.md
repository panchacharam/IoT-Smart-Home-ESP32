# 🏠 ESP32 Smart Home Automation

A complete **ESP32-based Smart Home Automation System** featuring a real-time WiFi dashboard, RFID-based smart door lock, OLED display, multiple environmental sensors, relay-controlled appliances, and servo-based door automation. The system enables live monitoring and remote control through any web browser connected to the same WiFi network.

---

## 📖 Overview

This project demonstrates an integrated IoT-based Smart Home Automation System built using the ESP32 microcontroller. It combines home security, environmental monitoring, and appliance control into a single embedded platform.

The ESP32 hosts a responsive web dashboard that displays live sensor data and allows users to control connected appliances remotely over WiFi. An RFID module provides secure door authentication, while an OLED display shows real-time system information.

---

## ✨ Features

- 🌐 Built-in ESP32 Web Server Dashboard
- 📡 Real-Time Sensor Monitoring
- 🔐 RFID-Based Door Authentication
- 🚪 Servo Motor Smart Door Lock
- 💡 3-Channel Relay Appliance Control
- 📺 OLED Live Status Display
- 🌡 Temperature Monitoring (DHT11)
- 💧 Humidity Monitoring
- 🔥 Gas Leakage Detection (MQ Sensor)
- 🚶 PIR Motion Detection
- 📏 Ultrasonic Distance Measurement
- 🔊 Sound Detection
- ☀ Ambient Light Detection (LDR)
- 🔔 Buzzer Alert System
- 📱 Responsive Dashboard with Auto Refresh

---

## 📷 Project Images

### Web Dashboard

![Dashboard](Images/Esp32web.png)

---

### Hardware Setup

![Hardware](Images/hardware(1).jpeg)

---

### Arduino IDE

![Code](Images/arduino(1).png)

---

## 🛠 Hardware Components

| Component | Quantity |
|-----------|----------|
| ESP32 DevKit V1 | 1 |
| RC522 RFID Module | 1 |
| SSD1306 OLED Display | 1 |
| DHT11 Temperature & Humidity Sensor | 1 |
| MQ Gas Sensor | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| PIR Motion Sensor | 1 |
| Sound Sensor Module | 1 |
| LDR Sensor | 1 |
| Servo Motor | 1 |
| 3-Channel Relay Module | 1 |
| Active Buzzer | 1 |
| Breadboard | 1 |
| Jumper Wires | As Required |
| USB Cable | 1 |

---

## 💻 Software Used

- Arduino IDE
- ESP32 Board Package
- HTML
- CSS
- JavaScript
- WebServer Library
- MFRC522 Library
- ESP32Servo Library
- Adafruit SSD1306 Library
- Adafruit GFX Library
- DHT Library

---

## 📚 Libraries Used

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <WebServer.h>
```

---

## 📌 GPIO Connections

| Component | GPIO |
|-----------|------|
| DHT11 | GPIO 4 |
| RFID SS | GPIO 5 |
| RFID RST | GPIO 2 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| Relay 1 | GPIO 26 |
| Relay 2 | GPIO 25 |
| Relay 3 | GPIO 15 |
| Servo Motor | GPIO 16 |
| PIR Sensor | GPIO 14 |
| Sound Sensor | GPIO 27 |
| Ultrasonic Trigger | GPIO 32 |
| Ultrasonic Echo | GPIO 33 |
| MQ Gas Sensor | GPIO 34 |
| LDR Sensor | GPIO 35 |
| Buzzer | GPIO 13 |

---

## 🌐 Web Dashboard

The ESP32 creates a local web server that provides a clean and responsive dashboard for monitoring and controlling the smart home system.

### Dashboard Features

- Live Temperature
- Live Humidity
- Gas Sensor Status
- Motion Detection
- Sound Detection
- Light Detection
- Distance Measurement
- Relay Control
- Door Lock Status
- WiFi Information
- Auto Refresh

---

## 🔐 RFID Smart Door

The RC522 RFID module is used for secure authentication.

### Operation

- Scan an authorized RFID card.
- ESP32 verifies the card UID.
- Servo motor unlocks the door.
- OLED updates the access status.
- Dashboard displays the latest door status.

Unauthorized cards are denied access.

---

## 🚪 Smart Door Lock

A servo motor acts as the electronic door lock.

Features:

- RFID Unlock
- Manual Lock/Unlock from Dashboard
- OLED Door Status Display

---

## 🌡 Environmental Monitoring

The DHT11 sensor continuously measures:

- Temperature
- Humidity

Values are displayed on both the OLED screen and the web dashboard.

---

## 🔥 Gas Detection

The MQ Gas Sensor continuously monitors gas concentration.

When gas exceeds the predefined threshold:

- Dashboard displays a warning
- OLED indicates alert
- Buzzer can be activated

---

## 🚶 Motion Detection

A PIR sensor detects human movement.

Dashboard displays:

- Motion Detected
- No Motion

Useful for home security applications.

---

## 📏 Distance Measurement

The HC-SR04 Ultrasonic Sensor measures the distance to nearby objects.

Applications:

- Door Monitoring
- Obstacle Detection
- Automation Trigger

---

## 🔊 Sound Detection

The sound sensor detects sudden noises and can be used for intrusion detection or smart automation.

---

## ☀ Light Detection

The LDR sensor monitors ambient light intensity.

Dashboard displays:

- Bright
- Dark

Suitable for automatic lighting applications.

---

## 💡 Relay Automation

The 3-channel relay module allows users to remotely control electrical appliances such as:

- Lights
- Fans
- Pumps
- Other AC Loads

Relays can be controlled directly from the web dashboard.

---

## 🔔 Buzzer Alert

The buzzer provides audible alerts for different system events, including:

- Gas Leak Detection
- Motion Detection
- Security Notifications

---

## ⚙ Working Principle

1. ESP32 connects to the configured WiFi network.
2. A web server is started on the ESP32.
3. All sensors continuously collect environmental data.
4. Sensor readings are displayed on the OLED display.
5. The web dashboard automatically refreshes with live data.
6. RFID authentication controls the smart door.
7. The servo motor locks or unlocks the door.
8. Relays control connected appliances.
9. The buzzer alerts users when abnormal conditions are detected.

---

## 📁 Project Structure

```
ESP32-Smart-Home-Automation
│
├── arduino(1).ino
├── README.md
│
├── Images
│   ├── Esp32web.png
│   ├── hardware(1).jpeg
│   └── arduino(1).png
│
└── LICENSE
```

---

## 🚀 Getting Started

### 1. Clone the Repository

```bash
git clone https://github.com/panchacharam/ESP32-Smart-Home-Automation.git
```

### 2. Open Arduino IDE

Open the project Arduino sketch.

### 3. Install Required Libraries

Install all libraries listed above using the Arduino Library Manager.

### 4. Configure WiFi

Update your WiFi credentials in the sketch:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 5. Select Board

```
ESP32 Dev Module
```

### 6. Upload the Code

Compile and upload the program to the ESP32.

### 7. Open Serial Monitor

Set the baud rate to:

```
115200
```

After connecting to WiFi, the ESP32 will display its IP address.

Open that IP address in any web browser connected to the same WiFi network.

---

## 🚀 Future Improvements

- MQTT Integration
- Firebase Cloud Logging
- Mobile Application
- ESP32-CAM Face Recognition
- Fingerprint Authentication
- Voice Assistant Integration
- Google Home Support
- Alexa Support
- OTA Firmware Updates
- Energy Monitoring

---

## 🎯 Applications

- Smart Home Automation
- Home Security System
- IoT Learning Projects
- Embedded Systems Development
- Engineering Mini Projects
- Final Year Projects
- Automation Research

---

## 🤝 Contributing

Contributions are welcome.

If you have ideas for improvements or new features, feel free to fork the repository and submit a Pull Request.

---

## 📜 License

This project is licensed under the MIT License.

---

## 👨‍💻 Author

**Panchacharam**

Electronics and Communication Engineering

Anna University Regional Campus Madurai

- GitHub: https://github.com/panchacharam
- LinkedIn: https://www.linkedin.com/in/panchacharam

---

⭐ If you found this project useful, please consider giving it a **Star** on GitHub!
