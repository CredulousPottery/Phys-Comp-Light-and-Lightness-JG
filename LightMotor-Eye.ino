#include <Servo.h>
#include "TinyFilmFestival.h"

int lightPin       = A0;
int lightValue     = 0;

Servo myServo;
int servoPin       = 9;
int angle          = 90;

int lightMid = 998;

void setup() {
  Serial.begin(9600);
  myServo.attach(servoPin);
  myServo.write(90);
}

void loop() {
  lightValue = analogRead(lightPin);

  if (lightValue < lightMid) {
    angle = moveServoA(180, 20);   // dark: move to 20° over 1.2 seconds
  } else {
    angle = moveServoA(-0,20);
  }

  Serial.print("Light: ");
  Serial.print(lightValue);
  Serial.print(" | Angle: ");
  Serial.println(angle);

  myServo.write(angle);
}
int moveServoA(int angle, unsigned long durationMs) {

  static float startAngle        = 0.0;
  static int   targetAngle       = -1;
  static unsigned long startTime = 0;

  if (angle != targetAngle) {
    startAngle  = myServo.read();
    targetAngle = angle;
    startTime   = millis();
  }

  unsigned long elapsed = millis() - startTime;
  float progress = (float)elapsed / (float)durationMs;

  if (progress >= 1.0) {
    targetAngle = -1;
    return angle;
  }

  float current = startAngle + (angle - startAngle) * progress;
  return (int)current;
}