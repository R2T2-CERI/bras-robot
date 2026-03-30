#ifndef SERVOS_H
#define SERVOS_H

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver(0x40);

#define NB_SERVOS     4
#define SERVO_FREQ    50
#define PULSE_MIN_US  500
#define PULSE_MID_US  1500
#define PULSE_MAX_US  2500

#define US_TO_TICKS(us) ((uint16_t)((us) * 4096UL * SERVO_FREQ / 1000000UL))

void bougerServo(uint8_t i, uint16_t p) {
  pca.setPWM(i, 0, US_TO_TICKS(p));
}

void relacherTout() {
  for (uint8_t i = 0; i < NB_SERVOS; i++) bougerServo(i, PULSE_MID_US);
}

void initialiserServos() {
  pca.begin();
  pca.setOscillatorFrequency(27000000);
  pca.setPWMFreq(SERVO_FREQ);
  for (uint8_t i = 0; i < NB_SERVOS; i++) bougerServo(i, PULSE_MID_US);
}

#endif