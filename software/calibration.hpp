#pragma once
#include <Arduino.h>
#include <EEPROM.h>
#include "definitions.hpp"
#include "motors.hpp"


/* =======================
   EEPROM LAYOUT
   ======================= */
// [ thresholds ][ padding ][ pathLength ][ path[] ]

constexpr int EEPROM_THRESH_SIZE  = NUM_SENSORS * sizeof(uint16_t);
constexpr int EEPROM_PATH_OFFSET  = EEPROM_THRESH_SIZE + 4;
constexpr int EEPROM_TOTAL_SIZE   = 512;

/* =======================
   INITIALIZATION
   ======================= */

inline void initSwitches()
{
    pinMode(SWITCH_1, INPUT_PULLUP);   // Calibration / Actual Run
    pinMode(SWITCH_2, INPUT_PULLUP);   // Dry Run
    pinMode(4, OUTPUT);                // LED
}

inline void initSensors()
{
    for (int i = 0; i < NUM_SENSORS; i++)
        pinMode(sensorPins[i], INPUT);
}

/* =======================
   SENSOR READ
   ======================= */

inline void readSensors()
{
    for (size_t i = 0; i < NUM_SENSORS; i++)
    {
        uint16_t val = analogRead(sensorPins[i]);
        sensorValues[i] = (val > thresholdValues[i]) ? 1 : 0;
    }
}

/* =======================
   SENSOR CALIBRATION
   ======================= */

void findThreshold()
{
    Serial.println("Calibrating sensors...");
    delay(2500);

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
        thresholdValues[i] = (whitest[i] + blackest[i]) / 2;

    Serial.println("Calibration complete.");
}

/* =======================
   THRESHOLD EEPROM
   ======================= */

void saveThresholdValues()
{
    EEPROM.begin(EEPROM_TOTAL_SIZE);

    for (size_t i = 0; i < NUM_SENSORS; i++)
        EEPROM.put(i * sizeof(uint16_t), thresholdValues[i]);

    EEPROM.commit();
    EEPROM.end();

    Serial.println("Thresholds saved to EEPROM.");
}

void loadThresholdValues()
{
    EEPROM.begin(EEPROM_TOTAL_SIZE);

    for (size_t i = 0; i < NUM_SENSORS; i++)
        EEPROM.get(i * sizeof(uint16_t), thresholdValues[i]);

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


void printPathDebug(const char* label = "PATH")
{
    Serial.print(label);
    Serial.print(" (len=");
    Serial.print(pathLength);
    Serial.print("): ");

    for (int i = 0; i < pathLength; i++)
    {
        switch (path[i])
        {
            case TURN_LEFT:     Serial.print("L "); break;
            case TURN_RIGHT:    Serial.print("R "); break;
            case TURN_STRAIGHT: Serial.print("S "); break;
            case TURN_BACK:     Serial.print("B "); break;
            default:            Serial.print("? "); break;
        }
    }
    Serial.println();
}

/* =======================
   MAZE EEPROM
   ======================= */

void saveMazeToEEPROM()
{
    EEPROM.begin(EEPROM_TOTAL_SIZE);

    EEPROM.write(EEPROM_PATH_OFFSET, pathLength);

    for (int i = 0; i < pathLength; i++)
        EEPROM.write(EEPROM_PATH_OFFSET + 1 + i, path[i]);

    EEPROM.commit();
    EEPROM.end();

    Serial.println("Maze path saved to EEPROM.");
}

void loadMazeFromEEPROM()
{
    EEPROM.begin(EEPROM_TOTAL_SIZE);

    pathLength = EEPROM.read(EEPROM_PATH_OFFSET);
    if (pathLength > 255) pathLength = 0;

    for (int i = 0; i < pathLength; i++)
    {
        path[i] = static_cast<Turn>(
            EEPROM.read(EEPROM_PATH_OFFSET + 1 + i)
        );
    }

    EEPROM.end();

    Serial.print("Maze loaded from EEPROM. Length = ");
    Serial.println(pathLength);
}

/* =======================
   MODE SELECTION
   ======================= */

void waitForCalibrationOrStart()
{
    Serial.println("=== MODE SELECTION ===");
    Serial.println("SWITCH_1 short press  : Calibrate");
    Serial.println("SWITCH_1 long press   : Actual Run");
    Serial.println("SWITCH_2 press        : Dry Run");

    while (true)
    {
        /* ---------- SWITCH 1 ---------- */
        if (digitalRead(SWITCH_1) == LOW)
        {
            unsigned long pressStart = millis();

            while (digitalRead(SWITCH_1) == LOW)
            {
                if (millis() - pressStart >= 3000)
                {
                    Serial.println("ACTUAL RUN selected");
                    currentMode = MODE_ACTUAL;

                    loadThresholdValues();
                    loadMazeFromEEPROM();
                    printThresholdValues();

                    printPathDebug();

                    delay(300);
                    Serial.println("Starting ACTUAL RUN...");
                    return;
                }
                delay(10);
            }

            /* Short press → Calibration */
            Serial.println("Calibrating...");
            currentMode = MODE_DRY;

            findThreshold();
            saveThresholdValues();
            printThresholdValues();

            Serial.println("Calibration done.");
            Serial.println("Press SWITCH_2 to start Dry Run.");
            delay(500);
        }

        /* ---------- SWITCH 2 ---------- */
        if (digitalRead(SWITCH_2) == LOW)
        {
            Serial.println("DRY RUN selected");
            currentMode = MODE_DRY;

            loadThresholdValues();
            printThresholdValues();

            delay(300);
            Serial.println("Starting DRY RUN...");
            return;
        }

        delay(100);
    }
}

/* =======================
   LED HELPERS
   ======================= */

inline void ledOn()
{
    digitalWrite(4, HIGH);
}

inline void ledOff()
{
    digitalWrite(4, LOW);
}
