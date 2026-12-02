#pragma once
#include "definitions.hpp"
#include "calibration.hpp"
#include "motors.hpp"
#include "pid.hpp"

/* =======================
   SENSOR HELPERS
   black = 1, white = 0
   ======================= */

inline bool isBlack(uint8_t i) { return sensorValues[i] == 1; }
inline bool isWhite(uint8_t i) { return sensorValues[i] == 0; }

inline bool leftPresent() 
{
    return isWhite(0) || isWhite(1); //test between && and ||
}

inline bool rightPresent() 
{
    return isWhite(5) || isWhite(6);
}

inline bool centerPresent() 
{
    return isWhite(2) || isWhite(3) || isWhite(4);
}

inline bool deadEndPresent()
{
    // dead end = all sensors see black
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        if (sensorValues[i] == 0) // white still present
            return false;
    }
    return true;
}

bool endZoneDetected()
{
    int whiteFrames = 0;

    for (int i = 0; i < 10; i++)
    {
        readSensors();

        bool allWhite = true;
        for (int j = 0; j < NUM_SENSORS; j++)
        {
            if (sensorValues[j] == 1)   // black seen
            {
                allWhite = false;
                break;
            }
        }

        if (allWhite)
            whiteFrames++;

        delayMicroseconds(300);
    }

    return whiteFrames >= 8;
}


/* =======================
   JUNCTION CONFIRMATION
   ======================= */

bool confirmJunction()
{
    int count = 0;

    for (int i = 0; i < 8; i++)
    {
        readSensors();

        // Case 1: branching junction
        if (leftPresent() || rightPresent())
            count++;

        // Case 2: dead end
        if (deadEndPresent())
            count++;

        delayMicroseconds(250);
    }

    return count >= 5;
}

/* =======================
   POST-TURN LINE ALIGN
   ======================= */

void reacquireLine()
{
    motorLeft(FORWARD, 80);
    motorRight(FORWARD, 80);

    while (true)
    {
        readSensors();
        if (centerPresent())
            break;
    }

    stopMotors();
}

/* =======================
   HANDLE JUNCTION
   ======================= */


void handleJunction()
{   
    readSensors();
    bool L = leftPresent() && leftPresent();
    bool R = rightPresent() && rightPresent();
    moveForwardTicks(700, 140); //for 8V
    stopMotors();
    
    readSensors();
    bool S = centerPresent(); //S is sampled after moving forward to distinguish between t and cross junctions

    if (endZoneDetected())
    {
        moveForwardTicks(1000, 140);
        stopMotors();
//        rgbLedWrite(RGB_BUILTIN, 0, 64, 0);
//        delay(2000);
        while (1); // permanent halt
    }
    
    if(L) 
    {
      turnLeft90();
    }
    else if (S) {}//moveForwardTicks(500, 140);}
    else if(R) 
    {
      turnRight90();
    }
    else if (!L && !R && !S) 
    {
      turnBack();
    }
//    else  moveForw/ardTicks(250, 140);

    //reacquireLine();
    fastPID();
}
