// Project: Waking Shadows - ESP32-H2 (Smooth Servo Panning & Motion Hold)
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_SSD1306.h>

// -------------------------------------------------------------
// Pin Definitions
// -------------------------------------------------------------
// 7-Pin Software SPI OLED Display
#define OLED_MOSI     4    // SDA pin on OLED -> GPIO 4
#define OLED_CLK      5    // SCK pin on OLED -> GPIO 5
#define OLED_DC       25   // DC pin on OLED  -> GPIO 25
#define OLED_RESET    22   // RES pin on OLED -> GPIO 22
#define OLED_CS       -1   // CS pin on OLED  -> Tied directly to GND

// PIR Sensors & Ultrasonic Proximity
#define PIR1_PIN      0    // Left PIR Motion Sensor
#define PIR2_PIN      1    // Right PIR Motion Sensor
#define TRIG_PIN      2    // Ultrasonic Trigger
#define ECHO_PIN      3    // Ultrasonic Echo

// Actuators & Visual/Audio Indicators
#define SERVO1_PIN    12   // Servo 1 PWM Signal
#define SERVO2_PIN    13   // Servo 2 PWM Signal
#define LED_RING_PIN  10   // NeoPixel Ring Data Input
#define BUZZER_PIN    11   // Active Buzzer Signal

// HuskyLens Hardware Serial (UART1)
#define HUSKY_RX_PIN  23   // ESP32 RX <- HuskyLens TX
#define HUSKY_TX_PIN  24   // ESP32 TX -> HuskyLens RX

// Configuration Constants
#define NUM_LEDS      16
#define MAX_CM        150

// -------------------------------------------------------------
// Customizable Angle & Timing Parameters
// -------------------------------------------------------------
#define SERVO_LEFT       30    // Target angle for Left motion (Degrees)
#define SERVO_CENTER     90    // Idle / Center angle (Degrees)
#define SERVO_RIGHT     150    // Target angle for Right motion (Degrees)

#define MIN_PULSE_US    500    // Pulse width for 0 degrees (Microseconds)
#define MAX_PULSE_US   2500    // Pulse width for 180 degrees (Microseconds)

const unsigned long MOTION_HOLD_MS = 2000; // Hold position 2s after motion stops
const unsigned int  SERVO_SPEED_MS = 15;   // Delay per 1° step (Lower = Faster)

// -------------------------------------------------------------
// Hardware & State Variables
// -------------------------------------------------------------
HardwareSerial hs(1);
Adafruit_NeoPixel strip(NUM_LEDS, LED_RING_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_SSD1306 oled(128, 64, OLED_MOSI, OLED_CLK, OLED_DC, OLED_RESET, OLED_CS);

// Global position trackers for smooth interpolation
int currentAngle1 = SERVO_CENTER;
int currentAngle2 = SERVO_CENTER;
unsigned long lastMotionTime = 0;
unsigned long lastServoStepTime = 0;

// -------------------------------------------------------------
// Direct HuskyLens UART Protocol Functions
// -------------------------------------------------------------
void hlSend(uint8_t cmd, const uint8_t *d = nullptr, uint8_t n = 0) {
  uint8_t p[16]; uint8_t i = 0;
  p[i++] = 0x55; p[i++] = 0xAA; p[i++] = 0x11; p[i++] = n; p[i++] = cmd;
  for (uint8_t k = 0; k < n; k++) p[i++] = d[k];
  uint8_t sum = 0; 
  for (uint8_t k = 0; k < i; k++) sum += p[k];
  p[i++] = sum;
  hs.write(p, i);
}

bool hlRead(uint8_t &cmd, uint8_t *buf, uint8_t &n, uint32_t timeoutMs) {
  uint32_t t0 = millis(); uint8_t st = 0;
  while (millis() - t0 < timeoutMs) {
    if (!hs.available()) continue;
    uint8_t b = hs.read();
    if (st == 0) { st = (b == 0x55) ? 1 : 0; }
    else if (st == 1) { st = (b == 0xAA) ? 2 : 0; }
    else if (st == 2) { st = 3; }
    else {
      n = b; 
      while (hs.available() < n + 2 && millis() - t0 < timeoutMs) {}
      if (hs.available() < n + 2) return false;
      cmd = hs.read();
      for (uint8_t k = 0; k < n && k < 32; k++) buf[k] = hs.read();
      hs.read();
      return true;
    }
  }
  return false;
}

int hlCount() {
  while (hs.available()) hs.read();
  hlSend(0x21, nullptr, 0);
  uint8_t c, d[32], n;
  if (!hlRead(c, d, n, 100) || c != 0x29) return -1;
  int count = d[0] | (d[1] << 8);
  for (int i = 0; i < count; i++) { if (!hlRead(c, d, n, 50)) break; }
  return count;
}

// -------------------------------------------------------------
// Native PWM Servo Drivers
// -------------------------------------------------------------
void writeServoPulse(uint8_t pin, int angle) {
  angle = constrain(angle, 0, 180);
  uint32_t pulseWidthUs = map(angle, 0, 180, MIN_PULSE_US, MAX_PULSE_US);
  uint32_t duty = (pulseWidthUs * 65535) / 20000; // 50 Hz period = 20,000us
  ledcWrite(pin, duty);
}

// Smoothly steps servos toward target angles non-blockingly
void updateServoPositions(int target1, int target2) {
  if (millis() - lastServoStepTime >= SERVO_SPEED_MS) {
    lastServoStepTime = millis();

    // Step Servo 1
    if (currentAngle1 < target1) currentAngle1++;
    else if (currentAngle1 > target1) currentAngle1--;

    // Step Servo 2
    if (currentAngle2 < target2) currentAngle2++;
    else if (currentAngle2 > target2) currentAngle2--;

    writeServoPulse(SERVO1_PIN, currentAngle1);
    writeServoPulse(SERVO2_PIN, currentAngle2);
  }
}

float readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW); 
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10); 
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  return (duration > 0) ? (duration * 0.0343 / 2.0) : -1.0;
}

// -------------------------------------------------------------
// System Setup
// -------------------------------------------------------------
void setup() {
  Serial.begin(115200); 
  delay(1000);

  pinMode(PIR1_PIN, INPUT); 
  pinMode(PIR2_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT); 
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Native ESP32 PWM Initialization (50 Hz, 16-bit)
  ledcAttach(SERVO1_PIN, 50, 16);
  ledcAttach(SERVO2_PIN, 50, 16);
  writeServoPulse(SERVO1_PIN, SERVO_CENTER);
  writeServoPulse(SERVO2_PIN, SERVO_CENTER);

  // OLED Init
  if (!oled.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("OLED init failed"));
  } else {
    oled.clearDisplay(); 
    oled.setTextColor(WHITE); 
    oled.setTextSize(1);
    oled.setCursor(0, 0); 
    oled.println(F("Waking Shadows")); 
    oled.println(F("Smooth Engine Ready"));
    oled.display();
  }

  // NeoPixel Ring Init
  strip.begin(); 
  strip.setBrightness(60);
  strip.clear(); 
  strip.show();

  // Startup Sound
  digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW);

  // Hardware Serial for HuskyLens
  hs.begin(9600, SERIAL_8N1, HUSKY_RX_PIN, HUSKY_TX_PIN);
}

// -------------------------------------------------------------
// Main Loop
// -------------------------------------------------------------
void loop() {
  bool m1 = digitalRead(PIR1_PIN);  // Left PIR State
  bool m2 = digitalRead(PIR2_PIN);  // Right PIR State
  
  if (m1 || m2) {
    lastMotionTime = millis();      // Reset hold timer when motion is detected
  }

  bool isMotionActive = (millis() - lastMotionTime < MOTION_HOLD_MS);

  int targetAngle1 = SERVO_CENTER;
  int targetAngle2 = SERVO_CENTER;
  float currentDist = -1.0;
  int people = hlCount();

  strip.clear();

  if (isMotionActive) {
    digitalWrite(BUZZER_PIN, HIGH);
    currentDist = readDistanceCM();

    if (m1 && !m2) {
      // LEFT MOTION
      targetAngle1 = SERVO_LEFT;
      targetAngle2 = SERVO_LEFT;
      for (int i = 0; i < NUM_LEDS / 2; i++) {
        strip.setPixelColor(i, strip.Color(0, 0, 255));
      }
    } 
    else if (!m1 && m2) {
      // RIGHT MOTION
      targetAngle1 = SERVO_RIGHT;
      targetAngle2 = SERVO_RIGHT;
      for (int i = NUM_LEDS / 2; i < NUM_LEDS; i++) {
        strip.setPixelColor(i, strip.Color(255, 20, 147));
      }
    } 
    else {
      // BOTH MOTION OR IN HOLD PERIOD
      targetAngle1 = SERVO_CENTER;
      targetAngle2 = SERVO_CENTER;
      for (int i = 0; i < NUM_LEDS; i++) {
        strip.setPixelColor(i, strip.Color(128, 0, 128));
      }
    }
  } 
  else {
    // IDLE STATE
    digitalWrite(BUZZER_PIN, LOW);
    targetAngle1 = SERVO_CENTER;
    targetAngle2 = SERVO_CENTER;
  }

  // Smoothly move servos towards targets
  updateServoPositions(targetAngle1, targetAngle2);

  strip.show();

  // Display Status
  oled.clearDisplay(); 
  oled.setCursor(0, 0);
  oled.print(F("PIR L: ")); oled.print(m1);
  oled.print(F(" | R: ")); oled.println(m2);

  oled.setCursor(0, 16);
  oled.print(F("Ang1: ")); oled.print(currentAngle1);
  oled.print(F(" | Ang2: ")); oled.println(currentAngle2);

  oled.setCursor(0, 32);
  oled.print(F("Targets: ")); 
  if (people >= 0) oled.println(people);
  else oled.println(F("Searching..."));

  oled.setCursor(0, 48);
  if (currentDist > 0 && currentDist < MAX_CM) {
    oled.print(F("Dist: ")); oled.print(currentDist, 1); oled.println(F(" cm"));
  } else {
    oled.println(F("Dist: Clear"));
  }

  oled.display();
}
