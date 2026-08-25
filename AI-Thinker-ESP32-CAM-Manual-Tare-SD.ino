/*
 * Project: AI-Thinker-ESP32-CAM-Manual-Tare-SD
 * Author: SOVIECY (https://github.com/SOVIECY)
 * Description: ESP32-CAM weighing system with 4x load cells (HX711) and SD card logging.
 */

#include <Arduino.h>
#include <HX711_ADC.h>
#include "FS.h"
#include "SD_MMC.h"

constexpr uint8_t HX711_DOUT_PIN = 13; 
constexpr uint8_t HX711_SCK_PIN = 4;  
constexpr uint8_t RED_LED_PIN = 33;

constexpr float CALIBRATION_FACTOR = 21271.5f;
constexpr float TARE_OFFSET = 416.07f;

constexpr float BASE_OFFSET_WEIGHT_KG = 1.60f;
constexpr float EXTRA_OFFSET_WEIGHT_KG = 0.00f;

constexpr unsigned long SERIAL_BAUD_RATE = 115200;
constexpr unsigned long STABILIZATION_TIME_MS = 2000;
constexpr unsigned long SAVE_INTERVAL_MS = 1000;

HX711_ADC loadCell(HX711_DOUT_PIN, HX711_SCK_PIN);
unsigned long measurementSequence = 1;

void initializeSdCard() {
  if (!SD_MMC.begin("/sdcard", true)) {
    Serial.println("ERROR: Failed to mount SD card!");
    while (true) {
      digitalWrite(RED_LED_PIN, LOW);
      delay(100);
      digitalWrite(RED_LED_PIN, HIGH);
      delay(100);
    }
  }

  Serial.println("SD card initialized successfully.");

  if (!SD_MMC.exists("/data.csv")) {
    File file = SD_MMC.open("/data.csv", FILE_WRITE);
    if (file) {
      file.println("Measurement;Timestamp_ms;Gross_Weight_kg;Net_Weight_kg");
      file.close();
      Serial.println("Created new file data.csv.");
    }
  }
}

void logDataToSdCard(float grossWeight, float netWeight) {
  File file = SD_MMC.open("/data.csv", FILE_APPEND);
  if (file) {
    file.print(measurementSequence);
    file.print(";");
    file.print(millis());
    file.print(";");
    file.print(grossWeight, 2);
    file.print(";");
    file.println(netWeight, 2);
    file.flush();
    file.close();

    Serial.print("LOG [#");
    Serial.print(measurementSequence);
    Serial.print("] Time: ");
    Serial.print(millis());
    Serial.print(" ms | Gross Weight: ");
    Serial.print(grossWeight, 2);
    Serial.print(" kg | Net Weight: ");
    Serial.print(netWeight, 2);
    Serial.println(" kg");

    measurementSequence++;
  } else {
    Serial.println("ERROR: Failed to open file for writing!");
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  delay(1000);
  Serial.println("\n--- SYSTEM START ---");

  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, HIGH);

  loadCell.begin();
  loadCell.setCalFactor(CALIBRATION_FACTOR);
  loadCell.start(STABILIZATION_TIME_MS, false);

  initializeSdCard();
}

void loop() {
  static bool isNewDataReady = false;
  static unsigned long lastSaveTimestamp = 0;
  static bool firstSampleSkipped = false;

  if (loadCell.update()) {
    isNewDataReady = true;
  }

  if (isNewDataReady && (millis() - lastSaveTimestamp >= SAVE_INTERVAL_MS)) {
    float currentRawWeight = loadCell.getData();

    if (!firstSampleSkipped) {
      firstSampleSkipped = true;
      isNewDataReady = false;
      lastSaveTimestamp = millis();
      return;
    }

    float grossWeight = currentRawWeight - TARE_OFFSET;
    float netWeight = grossWeight - BASE_OFFSET_WEIGHT_KG - EXTRA_OFFSET_WEIGHT_KG;

    logDataToSdCard(grossWeight, netWeight);

    isNewDataReady = false;
    lastSaveTimestamp = millis();
  }
}