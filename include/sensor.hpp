#pragma once

#include <Arduino.h>
#include <ModbusMaster.h>

class Sensor {
private:
    ModbusMaster node;
    HardwareSerial &serialPort;

    uint16_t readRegister(uint16_t reg);
    bool disableWriteProtection();

public:
    Sensor(HardwareSerial &port, uint8_t address);

    float getInstantFlowRate();
    float getAccumulatedFlow();
    bool resetAccumulatedFlowRate();
};

