#pragma once
#include <stdint.h>
/* =======================
   MOTOR DRIVER (TB6612)
   ======================= */

// Left motor
constexpr uint8_t MOTOR_LEFT_IN1  = 11;
constexpr uint8_t MOTOR_LEFT_IN2  = 12;
constexpr uint8_t MOTOR_LEFT_PWM  = 19;

// Right motor
constexpr uint8_t MOTOR_RIGHT_IN1 = 1;
constexpr uint8_t MOTOR_RIGHT_IN2 = 2;
constexpr uint8_t MOTOR_RIGHT_PWM = 18;

// Speed limits
constexpr uint8_t MAX_SPEED = 255;

// Base speeds (tune separately)
constexpr uint8_t BASE_SPEED_DRY    = 200;
constexpr uint8_t BASE_SPEED_ACTUAL = 200;
constexpr uint8_t TURN_SPEED = 150;


/* =======================
   ENCODERS
   ======================= */

// Left motor encoder
constexpr uint8_t MOTOR_LEFT_ENC_A  = 35;
constexpr uint8_t MOTOR_LEFT_ENC_B  = 36;

// Right motor encoder
constexpr uint8_t MOTOR_RIGHT_ENC_A = 37;
constexpr uint8_t MOTOR_RIGHT_ENC_B = 38;

constexpr uint8_t SWITCH_1 = 47;
constexpr uint8_t SWITCH_2 = 48;


/* =======================
   RUN MODES
   ======================= */

enum RunMode : uint8_t {
    MODE_DRY,
    MODE_ACTUAL
};


/* =======================
   MOTOR DIRECTION
   ======================= */

enum MotorDirection : uint8_t {
    FORWARD,
    BACKWARD
};


/* =======================
   TURN / PATH MEMORY
   ======================= */

enum Turn : uint8_t {
    TURN_LEFT,
    TURN_STRAIGHT,
    TURN_RIGHT,
    TURN_BACK
};


Turn path[256];
int pathLength = 0;

// Encoder ticks (to be calibrated)
constexpr uint16_t TURN_90_TICKS_LEFT  = 1700;
constexpr uint16_t TURN_90_TICKS_RIGHT  = 1700;
constexpr uint16_t TURN_180_TICKS = 3200;

/*
  turnLeft90(120);
  delay(1000);
  turnRight90(120);
  delay(1000);
  turnBack(120);
*/

/* =======================
   JUNCTION TYPES
   ======================= */

enum JunctionType : uint8_t {
    JUNC_STRAIGHT,
    JUNC_LEFT,
    JUNC_RIGHT,
    JUNC_T,
    JUNC_CROSS,
    JUNC_DEAD_END,
    JUNC_END,
    JUNC_STRAIGHT_LEFT,
    JUNC_STRAIGHT_RIGHT
};


/* =======================
   LINE SENSORS (CNY70)
   ======================= */

constexpr uint8_t NUM_SENSORS = 7;

// Order: LEFT → RIGHT
constexpr uint8_t sensorPins[NUM_SENSORS] = {5, 6, 7, 8, 3, 9, 10};

// 12-bit ADC values on ESP32
uint16_t sensorValues[NUM_SENSORS];
uint16_t thresholdValues[NUM_SENSORS];


/* =======================
   END ZONE LED
   ======================= */

// Using onboard RGB LED
constexpr uint8_t END_LED = 97;//RGB_BUILTIN
