#pragma once
#include <Arduino.h>
#include <EEPROM.h>
#include "definitions.hpp"

inline void initSwitches()
{
  pinMode(SWITCH_1, INPUT_PULLUP);
  pinMode(SWITCH_2, INPUT_PULLUP);
  pinMode(4, OUTPUT);
}

inline void initSensors()
{
  for (int i = 0; i < NUM_SENSORS; i++) pinMode(sensorPins[i], INPUT);
}

void readSensors()
{
    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        uint16_t val = analogRead(sensorPins[i]);
        sensorValues[i] = (val > thresholdValues[i]) ? 1 : 0;
    }
}

void findThreshold()
{
    Serial.println("Calibrating sensors...");
    delay(2500);

    // Spin in place
    motorLeft(BACKWARD, 120);
    motorRight(FORWARD, 120);

    uint16_t blackest[NUM_SENSORS];
    uint16_t whitest[NUM_SENSORS];

    for (size_t i = 0; i < NUM_SENSORS; i++)
	{
        blackest[i] = 4095;
        whitest[i]  = 0;
    }

    unsigned long startTime = millis();
    while (millis() - startTime < 3000)
    {
        for (size_t i = 0; i < NUM_SENSORS; i++)
        {
            uint16_t val = analogRead(sensorPins[i]);
            if (val > whitest[i])  whitest[i]  = val;
            if (val < blackest[i]) blackest[i] = val;
        }
    }

    stopMotors();

    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        thresholdValues[i] = (whitest[i] + blackest[i]) / 2;
    }

    Serial.println("Calibration complete.");
}

void saveThresholdValues()
{
    EEPROM.begin(NUM_SENSORS * sizeof(uint16_t));

    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        EEPROM.put(i * sizeof(uint16_t), thresholdValues[i]);
    }

    EEPROM.commit();
    EEPROM.end();

    Serial.println("Thresholds saved to EEPROM.");
}

void loadThresholdValues()
{
	EEPROM.begin(NUM_SENSORS * sizeof(uint16_t));

	for (size_t i = 0; i < NUM_SENSORS; i++)
	{
		EEPROM.get(i * sizeof(uint16_t), thresholdValues[i]);
	}

	EEPROM.end();

	Serial.println("Thresholds loaded from EEPROM.");
}

void printThresholdValues()
{
    Serial.println("Threshold Values:");
    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        Serial.print("Sensor ");
        Serial.print(i);
        Serial.print(": ");
        Serial.println(thresholdValues[i]);
    }
}


void waitForCalibrationOrStart()
{
    Serial.println("Calibration mode");
    Serial.println("LEFT  : Calibrate & Save");
    Serial.println("RIGHT : Load & Start");

    while (true)
    {
        if (digitalRead(SWITCH_1) == LOW)  // Calibrate
        {
            Serial.println("Calibrating...");
            findThreshold();
            saveThresholdValues();
            printThresholdValues();

            delay(500);
            Serial.println("Calibration done.");
            Serial.println("Press RIGHT to start.");
        }

        if (digitalRead(SWITCH_2) == LOW)  // Load & Start
        {
            Serial.println("Loading thresholds...");
            loadThresholdValues();
            printThresholdValues();

            delay(300);
            Serial.println("Starting bot...");
            break;   // EXIT LOOP → bot starts
        }

        delay(100); // debounce + CPU sanity
    }
}

void turnLeftTest(uint16_t durationMs) //510
{
    leftEncoderTicks = 0;
    rightEncoderTicks = 0;

    motorRight(BACKWARD, TURN_SPEED);
    motorLeft(FORWARD,  TURN_SPEED);

    delay(durationMs);

    stopMotors();

    Serial.print("Duration(ms): ");
    Serial.print(durationMs);
    Serial.print(" | L ticks: ");
    Serial.print(abs(leftEncoderTicks));
    Serial.print(" | R ticks: ");
    Serial.println(abs(rightEncoderTicks));
}

inline void ledOn()
{
  digitalWrite(4, HIGH);
}

inline void ledOff()
{
  digitalWrite(4, LOW);
}
