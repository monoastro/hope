#include "definitions.hpp"
#include "debug.hpp"
#include "motors.hpp"
#include "calibration.hpp"
#include "junction.hpp"
#include "pid.hpp"

void setup()
{
    Serial.begin(115200);

    analogReadResolution(12);

    initMotors();
    initSwitches();
    initSensors();
    waitForCalibrationOrStart();
    if (currentMode == MODE_ACTUAL)
    {
        resetPathIndex();
    }

    Serial.println("Setup complete. Bot starting...");
    delay(500);
}

void loop()
{
    lineFollowPID();
    if (confirmJunction())
    {
        moveForwardTicks(190, 140);
        if (currentMode == MODE_DRY)
        {
            handleJunctionDry();
        }
        else
        {
            handleJunctionActual();
        }
    }
}
