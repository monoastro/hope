#include "definitions.hpp"
#include "debug.hpp"
#include "motors.hpp"
#include "calibration.hpp"
#include "junction.hpp"
#include "pid.hpp"

void setup()
{
  Serial.begin(115200);
  rgbLedWrite(RGB_BUILTIN, 0, 64, 0);
  
  analogReadResolution(12);
  initMotors();
  initSwitches();
  initSensors();
  waitForCalibrationOrStart(); 
  rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
  Serial.println("Setup complete. Ready.");
  delay(1000);
}

void loop()
{
    lineFollowPID();

    if (confirmJunction())
    {
        moveForwardTicks(200, 140);
        
        handleJunction();
    }
}
