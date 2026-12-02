#pragma once
#include <Arduino.h>
#include "definitions.hpp"
#include "calibration.hpp"
#include "motors.hpp"


inline int getLinePosition()
{
    readSensors();

    int weightedSum = 0;
    int activeCount = 0;

    // sensors 0 → 6
    // position scale: 0,1000,...,6000
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        if (sensorValues[i])
        {
            weightedSum += i * 1000;
            activeCount++;
        }
    }

    if (activeCount == 0)
        return -1;  // line lost

    return weightedSum / activeCount;
}


static float Kp = 0.45;
static float Ki = 0.0;
static float Kd = 4.0;

static int lastError = 0;
static float integral = 0;

/* =====================================================
   LINE FOLLOW PID
   ===================================================== */

inline void lineFollowPID()
{
    int pos = getLinePosition();

    if (pos == -1)
    {
        // line lost → stop correction, let junction logic recover
        motorLeft(FORWARD, BASE_SPEED_DRY);
        motorRight(FORWARD, BASE_SPEED_DRY);
        return;
    }

    // Center sensor position = 3000
    int error = pos - 3000;

    integral += error;
    int derivative = error - lastError;
    lastError = error;

    int correction =
        (Kp * error) +
        (Ki * integral) +
        (Kd * derivative);

    int leftSpeed  = BASE_SPEED_DRY - correction;
    int rightSpeed = BASE_SPEED_DRY + correction;

    leftSpeed  = constrain(leftSpeed,  0, MAX_SPEED);
    rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);

    motorLeft(FORWARD, leftSpeed);
    motorRight(FORWARD, rightSpeed);
}

void fastPID()
{
    for (int j = 0; j < 10; j++)
    {
      int pos = getLinePosition();
      // Center sensor position = 3000
      int error = pos - 3000;
      int derivative = error - lastError;
      lastError = error;
  
      int correction =
          (0.4 * error) +
          (4 * derivative);
  
      int leftSpeed  = BASE_SPEED_DRY - correction;
      int rightSpeed = BASE_SPEED_DRY + correction;
  
      leftSpeed  = constrain(leftSpeed,  0, MAX_SPEED);
      rightSpeed = constrain(rightSpeed, 0, MAX_SPEED);
  
      motorLeft(FORWARD, leftSpeed);
      motorRight(FORWARD, rightSpeed);
    }
    
}
