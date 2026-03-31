// Created by Emre Guzel
// March 31 2026
// Description: Servo moves to 180 degrees when an object is closer than 50cm.

#include <Servo.h>

// Pin Definitions
const int trigPin = 3;
const int echoPin = 2;
const int servoPin = 4;

// Variables
Servo servoNumber8;
float duration, distance;

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);

  // Initialize Ultrasonic Sensor Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize Servo
  servoNumber8.attach(servoPin);
  servoNumber8.write(0); // Start at 0 degrees
}

void loop() {
  // 1. Trigger the Ultrasonic Sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. Calculate Distance
  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.0343) / 2;

  // 3. Print distance for debugging
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // 4. Logic: If distance is less than 50cm, move servo
  if (distance > 0 && distance < 50) {
    servoNumber8.write(180);
    delay(1000); // Hold position
    servoNumber8.write(0);
    delay(1000); // Return and wait
  } else {
    // Keep servo at 0 if nothing is detected
    servoNumber8.write(0);
  }

  delay(100); // Small delay for stability
}