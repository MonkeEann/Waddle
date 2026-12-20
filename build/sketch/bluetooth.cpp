#line 1 "/Users/monke_eann/Documents/Arduino/VibeCodingChallenge/bluetooth.cpp"
#include "bluetooth.h"
#include "pedometer.h"
#include <BLEUtils.h>

BLECharacteristic *stepCharacteristic;
BLECharacteristic *movementCharacteristic;
BLECharacteristic *resetCharacteristic;

std::atomic<bool> deviceConnected{false};
std::atomic<bool> resetRequested{false};


class MyServerCallbacks : public BLEServerCallbacks {
    void onConnect(BLEServer *server) override {
        deviceConnected = true;
        Serial.println("BLE Connected!");
    }

    void onDisconnect(BLEServer *server) override {
        deviceConnected = false;
        Serial.println("BLE Disconnected!");
        BLEDevice::startAdvertising();
    }
};

class MyResetCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *characteristic) override {
        auto value = characteristic->getValue();

        if (value.length() == 1 && value[0] == 1) {
        resetRequested = true;
        }
    }
};

void sendStepData() {
    uint8_t data[4] = {
        (uint8_t)(stepCount & 0xFF),
        (uint8_t)((stepCount >> 8) & 0xFF),
        (uint8_t)((stepCount >> 16) & 0xFF),
        (uint8_t)((stepCount >> 24) & 0xFF)
    };

    stepCharacteristic->setValue(data, sizeof(data));

    if (deviceConnected) {
        stepCharacteristic->notify();
    }
}
void sendMovementData(){
    float movement = getMovement();
    uint8_t buffer[sizeof(movement)];
    memcpy(buffer, &movement, sizeof(movement));

    movementCharacteristic->setValue(buffer, sizeof(buffer));

    if (deviceConnected){
        movementCharacteristic->notify();
    }
}
void setupBLE() {
    BLEDevice::init("StepBand");

    BLEServer *server = BLEDevice::createServer();
    server->setCallbacks(new MyServerCallbacks());

    BLEService *service = server->createService(SERVICE_UUID);

    stepCharacteristic = service->createCharacteristic(
        STEP_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY
    );

    stepCharacteristic->addDescriptor(new BLE2902());

    movementCharacteristic = service->createCharacteristic(
        MOVEMENT_UUID,
        BLECharacteristic::PROPERTY_READ |
        BLECharacteristic::PROPERTY_NOTIFY
    );

    movementCharacteristic ->addDescriptor(new BLE2902());

    resetCharacteristic = service->createCharacteristic(
        RESET_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );

    resetCharacteristic->setCallbacks(new MyResetCallbacks());

    sendStepData();
    sendMovementData();

    service->start();

    BLEAdvertising *advertising = BLEDevice::getAdvertising();
    advertising->addServiceUUID(SERVICE_UUID);
    advertising->setScanResponse(true);

    BLEDevice::startAdvertising();

    Serial.println("BLE Ready!");
    Serial.println("Device Name: StepBand");
}