#pragma once
#include "definitions.hpp"
#include "calibration.hpp"
#include "motors.hpp"
#include "pid.hpp"

/* =======================
   GLOBALS
   ======================= */

// Used only during ACTUAL RUN
static int pathIndex = 0;

/* Reset path replay index (called from main.ino) */
inline void resetPathIndex()
{
    pathIndex = 0;
}

/* =======================
   SENSOR HELPERS
   black = 1, white = 0
   ======================= */

inline bool isBlack(uint8_t i) { return sensorValues[i] == 1; }
inline bool isWhite(uint8_t i) { return sensorValues[i] == 0; }

inline bool leftPresent()
{
    return isWhite(0) || isWhite(1);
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
    for (int i = 0; i < NUM_SENSORS; i++)
    {
        if (sensorValues[i] == 0)
            return false;
    }
    return true;
}

/* =======================
   END ZONE DETECTION
   ======================= */

bool endZoneDetected()
{
    int whiteFrames = 0;

    for (int i = 0; i < 10; i++)
    {
        readSensors();

        bool allWhite = true;
        for (int j = 0; j < NUM_SENSORS; j++)
        {
            if (sensorValues[j] == 1)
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

bool endZoneDetectedActual()
{
    int whiteFrames = 0;

    for (int i = 0; i < 10; i++)
    {
        readSensors();

        bool allWhite = true;
        for (int j = 0; j < NUM_SENSORS; j++)
        {
            if (sensorValues[j] == 1)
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

        if (leftPresent() || rightPresent())
            count++;

        if (deadEndPresent())
            count++;

        delayMicroseconds(250);
    }

    return count >= 5;
}

/* =======================
   PATH SIMPLIFICATION
   Geometry-based (bias-agnostic)
   ======================= */

void simplifyPath()
{
    if (pathLength < 3)
        return;

    // Only simplify patterns: X, BACK, Y
    if (path[pathLength - 2] != TURN_BACK)
        return;

    Turn a = path[pathLength - 3];
    Turn c = path[pathLength - 1];

    auto angle = [](Turn t) -> int {
        switch (t)
        {
            case TURN_LEFT:     return -90;
            case TURN_RIGHT:    return  90;
            case TURN_BACK:     return 180;
            case TURN_STRAIGHT: return 0;
        }
        return 0;
    };

    int totalAngle = angle(a) + 180 + angle(c);

    // Normalize
    while (totalAngle > 180)  totalAngle -= 360;
    while (totalAngle < -180) totalAngle += 360;

    Turn result;
    if (totalAngle == 0)
        result = TURN_STRAIGHT;
    else if (totalAngle == 90)
        result = TURN_RIGHT;
    else if (totalAngle == -90)
        result = TURN_LEFT;
    else
        result = TURN_BACK;

    // Replace last 3 moves with simplified one
    path[pathLength - 3] = result;
    pathLength -= 2;
}

/* =======================
   DRY RUN HANDLER
   Explore + store + simplify
   ======================= */

void handleJunctionDry()
{
    readSensors();

    bool L = leftPresent();
    bool R = rightPresent();

    // Move into junction center
    moveForwardTicks(510, 140);
    stopMotors();

    readSensors();
    bool S = centerPresent();

    // END ZONE
    if (endZoneDetected())
    {
        moveForwardTicks(1500, 140);
        stopMotors();

        printPathDebug("FINAL DRY PATH");
        saveMazeToEEPROM();

        ledOn();
        while (1);
    }

    // RIGHT-BIASED DECISION
    if (R)
    {
        path[pathLength++] = TURN_RIGHT;
        simplifyPath();
        turnRight90();
    }
    else if (S)
    {
        path[pathLength++] = TURN_STRAIGHT;
        simplifyPath();
        // go straight
    }
    else if (L)
    {
        path[pathLength++] = TURN_LEFT;
        simplifyPath();
        turnLeft90();
    }
    else
    {
        path[pathLength++] = TURN_BACK;
        simplifyPath();
        turnBack();
    }

    fastPID();
}

/* =======================
   ACTUAL RUN HANDLER
   Replay EEPROM-loaded path
   ======================= */

void handleJunctionActual()
{
    if (pathIndex >= pathLength + 1)
        return;

    moveForwardTicks(510, 140);
    stopMotors();

    // END ZONE
    if (endZoneDetected())
    {
        moveForwardTicks(1500, 140);
        stopMotors();
        
        ledOn();
        while (1);
    }

    

    Turn t = path[pathIndex++];

    switch (t)
    {
        case TURN_LEFT:
            turnLeft90();
            break;

        case TURN_RIGHT:
            turnRight90();
            break;

        case TURN_BACK:
            turnBack();
            break;

        case TURN_STRAIGHT:
        default:
            // no turn
            break;
    }

    fastPID();
}
