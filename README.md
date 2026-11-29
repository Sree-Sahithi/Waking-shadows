# Waking Shadows
### Variations Are Perceived as Objects

**Vedanta Makeathon | Team Niirvikara | 4th Prize**

---

## About the Project

Waking Shadows is an interactive, motion-triggered light installation developed during the Vedanta Makeathon (Tattva 6).

The project explores the philosophical concept that variations are perceived as objects. It translates this idea into an interactive hardware experience where motion and visual changes trigger responses through an integrated electronic system.

The prototype combines PIR motion sensors, an ultrasonic sensor, a HuskyLens AI Vision Camera and an ESP32-H2 microcontroller with multiple output devices to create an interactive installation.

## Project Objectives

- Translate a philosophical concept into an interactive hardware installation.
- Explore motion detection and AI-based visual recognition.
- Integrate multiple sensors and electronic output devices.
- Develop interactive visual and audio feedback.
- Gain practical experience in embedded systems, circuit design and hardware interfacing.

## Hardware Components

### Input Devices
- 2 × PIR Motion Sensors
- 1 × HC-SR04 Ultrasonic Sensor
- 1 × HuskyLens AI Vision Camera

### Processing Unit
- ESP32-H2 Microcontroller

### Output Devices
- 2 × Micro Servo Motors
- 16-LED WS2812B NeoPixel Ring
- Active Buzzer
- 7-Pin SPI OLED Display

### Power Supply
- External 5V Power Supply
- Common Ground (GND)

## System Architecture

The system follows an Input → Processing → Output architecture.

### Input Layer
- Left PIR Motion Sensor
- Right PIR Motion Sensor
- Ultrasonic Sensor
- HuskyLens AI Vision Camera

### Processing Layer
- ESP32-H2 Microcontroller

### Output Layer
- Servo Motor 1
- Servo Motor 2
- 16-LED NeoPixel Ring
- Active Buzzer
- SPI OLED Display

### System Block Diagram

The following diagram illustrates the overall system architecture, including the input sensors, microcontroller and output devices.

![Waking Shadows System Block Diagram](system-block-diagram.png)

## Circuit Diagram and Hardware Connections

The circuit diagram illustrates the interfacing of the ESP32-H2 microcontroller with the input sensors and output devices.

It includes connections for:
- PIR motion sensors
- HC-SR04 ultrasonic sensor
- HuskyLens AI Vision Camera
- Micro servo motors
- NeoPixel LED ring
- Active buzzer
- SPI OLED display

The system uses an external 5V power supply with a common ground connection.

![Waking Shadows Circuit Diagram](waking-shadows-circuit-diagram.png)

## AI Vision Integration

The project incorporates the HuskyLens AI Vision Camera, which supports various visual recognition functions:

- Face Recognition
- Object Recognition
- Object Tracking
- Color Recognition

The HuskyLens communicates with the ESP32-H2 through UART serial communication.

The project firmware also includes communication with the HuskyLens to retrieve detection-count information.

## Working Principle

1. **Motion Detection:** Two PIR sensors detect movement in the surrounding environment.
2. **Distance Measurement:** The HC-SR04 ultrasonic sensor measures the distance to nearby objects.
3. **AI Vision Processing:** The HuskyLens provides visual recognition capabilities and communicates with the microcontroller.
4. **Signal Processing:** The ESP32-H2 processes the sensor inputs and determines the corresponding responses.
5. **Mechanical Response:** Two servo motors move smoothly towards their target positions based on detected motion.
6. **Visual Feedback:** The NeoPixel ring displays different lighting patterns depending on the motion detected.
7. **Display Output:** The OLED displays sensor states, servo angles, detection count and distance information.
8. **Audio Feedback:** The active buzzer provides an audible indication during motion detection.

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

## Software and Implementation

The firmware was developed using Arduino IDE and C++ for the ESP32-H2 microcontroller.

### Key Implementations

- Dual PIR-based motion detection.
- Ultrasonic distance measurement.
- HuskyLens UART communication.
- PWM-based servo motor control.
- Smooth servo movement using angle interpolation.
- Motion-responsive NeoPixel LED patterns.
- OLED-based system status monitoring.
- Buzzer-based audio feedback.
- Motion hold mechanism with a 2-second delay.

### Libraries Used

- Arduino.h
- Adafruit_NeoPixel.h
- Adafruit_SSD1306.h

## Source Code

The complete project firmware is available in the repository.

**[View ESP32-H2 Source Code](Source-Code/waking_shadows.ino)**

## Project Gallery

### Working Hardware Prototype

![Waking Shadows Prototype](waking-shadows-prototype.jpg)

## My Contributions

As a member of Team Niirvikara, my contributions included:

- Assisted in preparing the system block diagram and understanding the overall hardware architecture.
- Participated in circuit connections and interfacing of electronic components.
- Contributed to hardware testing, troubleshooting and debugging.
- Assisted in developing, debugging and integrating AI-assisted embedded code.
- Collaborated in the physical construction and successful demonstration of the prototype.

## Achievement

**4th Prize – Vedanta Makeathon**

Participated as a member of Team Niirvikara and contributed to the development and demonstration of the physical working prototype.

## Team

**Team Niirvikara**

**Event:** Vedanta Makeathon – Tattva 6

---

*An interactive hardware installation exploring the relationship between motion, perception and visual recognition.*
