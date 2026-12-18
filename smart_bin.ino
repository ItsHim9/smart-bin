#include <Servo.h>

// Pins
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;
const int MANUAL_BTN_PIN = 7; // optional manual override

// Settings (tune these for your build)
const int CLOSED_ANGLE = 0;   // servo angle when lid closed
const int OPEN_ANGLE = 70;    // servo angle when lid open (adjust)
const unsigned long AUTO_CLOSE_MS = 5000UL; // how long to stay open (ms)
const int DETECT_DISTANCE_CM = 15; // detection threshold (cm)
const int SAMPLES = 5; // number of readings to average
const unsigned long MIN_STABLE_MS = 100; // how long detection must be stable to open
const int OPEN_CLOSE_STEP_DELAY_MS = 10; // smooth motion speed

Servo lidServo;

// state
bool isOpen = false;
unsigned long lastOpenTime = 0;
unsigned long detectStart = 0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MANUAL_BTN_PIN, INPUT_PULLUP);

  lidServo.attach(SERVO_PIN);
  lidServo.write(CLOSED_ANGLE);
  delay(500);
}

// measure distance in cm using HC-SR04
long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000UL); // 30ms timeout
  if (duration == 0) return -1;
  long distanceCm = duration / 29 / 2;
  return distanceCm;
}

// get averaged distance (ignores -1 readings)
long averageDistance() {
  long sum = 0;
  int count = 0;
  for (int i = 0; i < SAMPLES; i++) {
    long d = readDistanceCm();
    if (d > 0) {
      sum += d;
      count++;
    }
    delay(10);
  }
  if (count == 0) return -1;
  return sum / count;
}

void openLid() {
  if (!isOpen) {
    lidServo.attach(SERVO_PIN);
    for (int pos = CLOSED_ANGLE; pos <= OPEN_ANGLE; pos++) {
      lidServo.write(pos);
      delay(OPEN_CLOSE_STEP_DELAY_MS);
    }
    isOpen = true;
    lastOpenTime = millis();
    Serial.println("Lid opened smoothly");
  }
}

void closeLid() {
  if (isOpen) {
    for (int pos = OPEN_ANGLE; pos >= CLOSED_ANGLE; pos--) {
      lidServo.write(pos);
      delay(OPEN_CLOSE_STEP_DELAY_MS);
    }
    lidServo.detach(); // optional: reduce jitter/noise
    isOpen = false;
    Serial.println("Lid closed smoothly");
  }
}

void loop() {
  // manual button (active low) - hold to keep open
  if (digitalRead(MANUAL_BTN_PIN) == LOW) {
    openLid();
    lastOpenTime = millis();
  }

  long dist = averageDistance();
  if (dist > 0) {
    Serial.print("Distance: ");
    Serial.print(dist);
    Serial.println(" cm");
  } else {
    Serial.println("No echo");
  }

  // detection logic: require stable detection
  if (dist > 0 && dist <= DETECT_DISTANCE_CM) {
    if (detectStart == 0) detectStart = millis();
    else if (millis() - detectStart >= MIN_STABLE_MS) {
      openLid();
    }
  } else {
    detectStart = 0;
  }

  // auto-close after timeout, with hysteresis
  if (isOpen) {
    if (millis() - lastOpenTime >= AUTO_CLOSE_MS) {
      long d2 = averageDistance();
      if (d2 < 0 || d2 > DETECT_DISTANCE_CM + 5) { // +5cm hysteresis
        closeLid();
      } else {
        lastOpenTime = millis(); // extend while object still present
      }
    }
  }

  delay(100); // loop pacing
}
