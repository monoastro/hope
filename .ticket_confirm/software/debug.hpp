#pragma once
#include "definitions.hpp"
#include <stdint.h>
#include "motors.hpp"


void printEncoders()
{
   Serial.print(digitalRead(MOTOR_LEFT_ENC_A));
   Serial.print(" ");
   Serial.print(digitalRead(MOTOR_LEFT_ENC_B));
   Serial.print(" ");
   Serial.print(digitalRead(MOTOR_RIGHT_ENC_A));
   Serial.print(" ");
   Serial.print(digitalRead(MOTOR_RIGHT_ENC_B));
   Serial.println(" ");
}

void printSensorValues()
{
  for(size_t i = 0; i<NUM_SENSORS; i++)
  {
    Serial.print(sensorValues[i]);
    Serial.print(" ");
  }
  Serial.println();
}


void printSensorValuesAnalog()
{
  Serial.print("Sensors: ");
  for(size_t i = 0; i<NUM_SENSORS; i++)
  {
    Serial.print(analogRead(sensorPins[i]));
    Serial.print("\t");
  }
  Serial.println();
}

void handleSerialTurnCommands()
{
    if (!Serial.available())
        return;

    char cmd = Serial.read();

    switch (cmd)
    {
        case 'l':   // left
        case 'L':
            Serial.println("Turn left 90");
            turnLeft90();
            break;

        case 'r':   // right
        case 'R':
            Serial.println("Turn right 90");
            turnRight90();
            break;

        case 'b':   // back
        case 'B':
            Serial.println("Turn back 180");
            turnBack();
            break;

        case 's':   // stop
        case 'S':
            Serial.println("Stop motors");
            stopMotors();
            break;

        default:
            Serial.println("Unknown command: l r b s");
            break;
    }
}

bool ledOn = 0;
void toggleLED()
{
    if(ledOn) rgbLedWrite(RGB_BUILTIN, 0, 0, 0);
    else rgbLedWrite(RGB_BUILTIN, 255, 255, 255);
    ledOn = !ledOn;
}
