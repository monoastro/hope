#pragma once
#include <Arduino.h>
#include "debug.hpp"

/* =======================
   Encoder counters
   ======================= */

volatile int32_t leftEncoderTicks  = 0;
volatile int32_t rightEncoderTicks = 0;

/* =======================
   Encoder ISRs
   ======================= */

void IRAM_ATTR leftEncoderA_ISR() {
    if (digitalRead(MOTOR_LEFT_ENC_A) != digitalRead(MOTOR_LEFT_ENC_B)) {
        leftEncoderTicks++;
    } else {
        leftEncoderTicks--;
    }
}

void IRAM_ATTR leftEncoderB_ISR() {
    if (digitalRead(MOTOR_LEFT_ENC_A) == digitalRead(MOTOR_LEFT_ENC_B)) {
        leftEncoderTicks++;
    } else {
        leftEncoderTicks--;
    }
}

void IRAM_ATTR rightEncoderA_ISR() {
    if (digitalRead(MOTOR_RIGHT_ENC_A) != digitalRead(MOTOR_RIGHT_ENC_B)) {
        rightEncoderTicks++;
    } else {
        rightEncoderTicks--;
    }
}

void IRAM_ATTR rightEncoderB_ISR() {
    if (digitalRead(MOTOR_RIGHT_ENC_A) == digitalRead(MOTOR_RIGHT_ENC_B)) {
        rightEncoderTicks++;
    } else {
        rightEncoderTicks--;
    }
}


/* =======================
   Motor low-level control
   ======================= */

inline void motorLeft(MotorDirection dir, uint8_t pwm) 
{
    pwm = constrain(pwm, 0, MAX_SPEED);

    if (dir == FORWARD) 
    {
        digitalWrite(MOTOR_LEFT_IN1, LOW);
        digitalWrite(MOTOR_LEFT_IN2, HIGH);
    } else {
        digitalWrite(MOTOR_LEFT_IN1, HIGH);
        digitalWrite(MOTOR_LEFT_IN2, LOW);
    }

    ledcWrite(MOTOR_LEFT_PWM, pwm);
}

inline void motorRight(MotorDirection dir, uint8_t pwm) {
    pwm = constrain(pwm, 0, MAX_SPEED);

    if (dir == FORWARD) {
        digitalWrite(MOTOR_RIGHT_IN1, LOW);
        digitalWrite(MOTOR_RIGHT_IN2, HIGH);
    } else {
        digitalWrite(MOTOR_RIGHT_IN1, HIGH);
        digitalWrite(MOTOR_RIGHT_IN2, LOW);
    }

    ledcWrite(MOTOR_RIGHT_PWM, pwm);
}

inline void stopMotors() 
{
    ledcWrite(MOTOR_LEFT_PWM, 0);
    ledcWrite(MOTOR_RIGHT_PWM, 0);
}

/* =======================
   Initialization
   ======================= */

inline void initMotors() 
{
    pinMode(MOTOR_LEFT_IN1, OUTPUT);
    pinMode(MOTOR_LEFT_IN2, OUTPUT);
    pinMode(MOTOR_RIGHT_IN1, OUTPUT);
    pinMode(MOTOR_RIGHT_IN2, OUTPUT);

    // PWM setup (new LEDC API)
    constexpr uint32_t MOTOR_PWM_FREQ = 20000; // 20 kHz
    constexpr uint8_t  MOTOR_PWM_RES  = 8;     // 8-bit

    ledcAttach(MOTOR_LEFT_PWM,  MOTOR_PWM_FREQ, MOTOR_PWM_RES);
    ledcAttach(MOTOR_RIGHT_PWM, MOTOR_PWM_FREQ, MOTOR_PWM_RES);

    // Encoders
    pinMode(MOTOR_LEFT_ENC_A, INPUT_PULLUP);
    pinMode(MOTOR_LEFT_ENC_B, INPUT_PULLUP);
    pinMode(MOTOR_RIGHT_ENC_A, INPUT_PULLUP);
    pinMode(MOTOR_RIGHT_ENC_B, INPUT_PULLUP);
    
    attachInterrupt(digitalPinToInterrupt(MOTOR_LEFT_ENC_A),  leftEncoderA_ISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(MOTOR_LEFT_ENC_B),  leftEncoderB_ISR, CHANGE);
    
    attachInterrupt(digitalPinToInterrupt(MOTOR_RIGHT_ENC_A), rightEncoderA_ISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(MOTOR_RIGHT_ENC_B), rightEncoderB_ISR, CHANGE);


    stopMotors();
}

/* =======================
   Encoder helpers
   ======================= */

inline void resetEncoders() {
    noInterrupts();
    leftEncoderTicks  = 0;
    rightEncoderTicks = 0;
    interrupts();
}

inline int32_t getLeftTicks() {
    return leftEncoderTicks;
}

inline int32_t getRightTicks() {
    return rightEncoderTicks;
}

/* =======================
   Movement primitives
   ======================= */

inline void moveForwardTicks(uint16_t ticks, uint8_t speed) 
{
    resetEncoders();

    motorLeft(FORWARD, speed);
    motorRight(FORWARD, speed);

    while (abs(leftEncoderTicks) < ticks || abs(rightEncoderTicks) < ticks) {
        // blocking wait
    }

    stopMotors();
}

inline void moveBackwardTicks(uint16_t ticks, uint8_t speed) {
    resetEncoders();

    motorLeft(BACKWARD, speed);
    motorRight(BACKWARD, speed);

    while (abs(leftEncoderTicks) < ticks || abs(rightEncoderTicks) < ticks) {
        // blocking wait
    }

    stopMotors();
}

void readSensorsTurn()
{
    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        uint16_t val = analogRead(sensorPins[i]);
        sensorValues[i] = (val > thresholdValues[i]) ? 1 : 0;
    }
}

inline void turnLeft90(uint8_t speed = TURN_SPEED) {
    resetEncoders();

    motorLeft(BACKWARD, speed);
    motorRight(FORWARD, speed);

    while ((abs(leftEncoderTicks) < TURN_90_TICKS_LEFT || abs(rightEncoderTicks) < TURN_90_TICKS_LEFT) || (sensorValues[3])) 
    {
      readSensorsTurn();
    }

    stopMotors();
}


inline void turnRight90(uint8_t speed = TURN_SPEED) {
    resetEncoders();

    motorLeft(FORWARD, speed);
    motorRight(BACKWARD, speed);

    while ((abs(leftEncoderTicks) < TURN_90_TICKS_RIGHT || abs(rightEncoderTicks) < TURN_90_TICKS_RIGHT) || (sensorValues[3]) ) 
    {
      readSensorsTurn();
    }

    stopMotors();
}

inline void turnBack(uint8_t speed = TURN_SPEED) {
    resetEncoders();

    motorLeft(FORWARD, speed);
    motorRight(BACKWARD, speed);

    while ((abs(leftEncoderTicks) < TURN_180_TICKS || abs(rightEncoderTicks) < TURN_180_TICKS) || (sensorValues[3])) {
      readSensorsTurn();
    }

    stopMotors();
}
