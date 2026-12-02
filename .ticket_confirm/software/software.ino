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
  Serial.println("Setup complete. Ready.");
  delay(1000);
}

void loop()
{
    lineFollowPID(); 
    if (confirmJunction()) 
    { 
       stopMotors(); 
       delay(10); 
       JunctionType j = detectJunction(); 
       handleJunction(j); 
   }


}
