# Waking Shadows
### Variations Are Perceived as Objects

**Vedanta Makeathon | Team Niirvikara | 4th Prize**

---

## About the Project

Waking Shadows is an interactive motion-triggered light installation developed during the Vedanta Makeathon (Tattva 6).

The project explores the philosophical concept that variations are perceived as objects. It translates this concept into an interactive hardware experience where motion and visual changes trigger responses through an integrated electronic system.

The prototype combines PIR motion sensors, an ultrasonic sensor, a HuskyLens AI Vision Camera and an ESP32-H2 microcontroller with multiple output devices to create an interactive installation.

## Project Objectives

- Translate a philosophical concept into an interactive hardware installation.
- Explore motion detection and AI-based visual recognition.
- Integrate multiple sensors and electronic output devices.
- Develop real-time visual and audio feedback.
- Gain practical experience in embedded systems, circuit design and hardware interfacing.

## Hardware Components

### Input Devices
- 2 × PIR Motion Sensors
- 1 × Ultrasonic Sensor
- 1 × HuskyLens AI Vision Camera

### Processing Unit
- ESP32-H2 Microcontroller

### Output Devices
- 2 × Servo Motors
- 16-LED NeoPixel Ring
- Active Buzzer
- 7-Pin SPI OLED Display

### Power Supply
- 5V Power Supply
- Common Ground (GND)

## AI Vision Capabilities

The project incorporates the HuskyLens AI Vision Camera, which provides visual recognition capabilities:

- **Face Recognition:** Detecting and recognizing trained faces.
- **Object Recognition:** Identifying objects within the camera's field of view.
- **Object Tracking:** Tracking the movement of detected objects.
- **Color Recognition:** Identifying different colors.

The HuskyLens communicates with the ESP32-H2 through a UART interface.

## Working Principle

1. **Motion Detection:** Two PIR sensors detect movement in the surrounding environment.
2. **Distance Measurement:** The ultrasonic sensor measures the distance to nearby objects.
3. **AI Vision Processing:** The HuskyLens camera performs visual recognition, including face, object and color recognition, along with object tracking.
4. **Signal Processing:** The ESP32-H2 receives and processes the sensor inputs.
5. **Mechanical Response:** Two servo motors provide controlled mechanical movement.
6. **Visual Feedback:** The 16-LED NeoPixel ring responds through lighting effects.
7. **Display Output:** The OLED display provides visual information.
8. **Audio Feedback:** The active buzzer provides audible indications.

## System Architecture

The system follows an Input → Processing → Output architecture.

### Input Layer
- Left PIR Sensor
- Right PIR Sensor
- Ultrasonic Sensor
- HuskyLens AI Vision Camera

### Processing Layer
- ESP32-H2 Microcontroller

### Output Layer
- Servo Motor 1
- Servo Motor 2
- 16-LED NeoPixel Ring
- Active Buzzer
- 7-Pin SPI OLED Display

### Power Layer
- 5V Power Supply
- Common Ground (GND)

## GPIO Pin Configuration

| Component | ESP32-H2 GPIO |
|---|---|
| Left PIR Sensor | GPIO 0 |
| Right PIR Sensor | GPIO 1 |
| Ultrasonic Trigger | GPIO 2 |
| Ultrasonic Echo | GPIO 3 |
| OLED MOSI | GPIO 4 |
| OLED CLK | GPIO 5 |
| NeoPixel Ring | GPIO 10 |
| Active Buzzer | GPIO 11 |
| Servo Motor 1 | GPIO 12 |
| Servo Motor 2 | GPIO 13 |
| HuskyLens UART RX | GPIO 23 |
| HuskyLens UART TX | GPIO 24 |
| OLED DC | GPIO 25 |
| OLED Reset | GPIO 22 |

## My Contributions

As a member of Team Niirvikara, my contributions included:

- Assisted in preparing the system block diagram and understanding the overall hardware architecture.
- Participated in circuit connections and interfacing of electronic components.
- Contributed to hardware testing, troubleshooting and debugging.
- Assisted in developing, debugging and integrating AI-assisted embedded code.
- Collaborated in the physical construction and successful demonstration of the prototype.

## Technologies & Concepts

- Embedded Systems
- ESP32-H2 Microcontroller
- PIR Motion Sensors
- Ultrasonic Sensors
- HuskyLens AI Vision Sensor
- Face and Object Recognition
- Object Tracking and Color Detection
- Servo Motor Interfacing
- NeoPixel LED Interfacing
- SPI OLED Display
- UART Communication
- Circuit Design and Hardware Debugging
- AI-Assisted Code Development

## Project Gallery

Project photographs, hardware setup and circuit connections will be added here.

## Achievement

**4th Prize – Vedanta Makeathon**

Participated as a member of Team Niirvikara and contributed to the development and demonstration of the physical working prototype.

## Team

**Team Niirvikara**

**Event:** Vedanta Makeathon – Tattva 6

---

*An interactive hardware installation exploring the relationship between motion, perception and visual recognition.*
