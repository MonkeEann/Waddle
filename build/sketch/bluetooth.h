#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/bluetooth.h"
#pragma once

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <atomic>
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define STEP_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define MOVEMENT_UUID "88B1F277-9A40-45EE-A8BB-989DC080817D"
#define RESET_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a9"

// Bluetooth Connection Vars
extern BLECharacteristic *stepCharacteristic;
extern BLECharacteristic *movementCharacteristic;
extern BLECharacteristic *resetCharacteristic;

extern std::atomic<bool> deviceConnected;
extern std::atomic<bool> resetRequested;

//Functions
void sendStepData();
void sendMovementData();
void setupBLE();