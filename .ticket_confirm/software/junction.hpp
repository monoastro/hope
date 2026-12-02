#pragma once
#include "definitions.hpp"
#include "calibration.hpp"
#include "motors.hpp"

/* =======================
   SENSOR HELPERS
   black = 1, white = 0
   ======================= */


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


inline bool isBlack(uint8_t i) { return sensorValues[i] == 1; }
inline bool isWhite(uint8_t i) { return sensorValues[i] == 0; }

inline bool leftPresent() {
    return isWhite(0) || isWhite(1);
}

inline bool rightPresent() {
    return isWhite(5) || isWhite(6);
}

inline bool centerPresent() {
    return isWhite(2) || isWhite(3) || isWhite(4);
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
   JUNCTION CLASSIFICATION
   ======================= */

JunctionType detectJunction()
{
    readSensors();

    bool L = leftPresent();
    bool R = rightPresent();
    bool C = centerPresent();

    if (!L && !R && !C) return JUNC_DEAD_END;
    if (L && R && C)    return JUNC_CROSS;
    if (L && R && !C)   return JUNC_T;
    if (L && !R && C)   return JUNC_STRAIGHT_LEFT;
    if (!L && R && C)   return JUNC_STRAIGHT_RIGHT;
    if (L && !R && !C)  return JUNC_LEFT;
    if (!L && R && !C)  return JUNC_RIGHT;
    if (!L && !R && C)  return JUNC_STRAIGHT;

    return JUNC_STRAIGHT;
}

/* =======================
   TURN DECISION (LEFT-HAND)
   ======================= */

Turn decideTurn(JunctionType j)
{
    switch (j)
    {
        case JUNC_DEAD_END:        return TURN_BACK;
        case JUNC_LEFT:
        case JUNC_STRAIGHT_LEFT:
        case JUNC_T:
        case JUNC_CROSS:           return TURN_LEFT;
        case JUNC_STRAIGHT:
        case JUNC_STRAIGHT_RIGHT:  return TURN_STRAIGHT;
        case JUNC_RIGHT:           return TURN_RIGHT;
        default:                   return TURN_STRAIGHT;
    }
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

void handleJunction(JunctionType j)
{
    
    Turn t = decideTurn(j);
    path[pathLength++] = t;
    moveForwardTicks(1000, 140);
    stopMotors();
    switch (t)
    {
        case TURN_LEFT:   turnLeft90();  break;
        case TURN_RIGHT:  turnRight90(); break;
        case TURN_BACK:   turnBack();    break;
        case TURN_STRAIGHT:
        default:
            moveForwardTicks(250, 140);  // clear junction
            break;
    }

    reacquireLine();
}
