#include "sensor.hpp"

class Sensor {
private:
  ModbusMaster node;
  HardwareSerial &serialPort;

  uint16_t readRegister(uint16_t reg) {
    uint8_t result = node.readHoldingRegisters(reg, 1);
    if (result == node.ku8MBSuccess) {
      return node.getResponseBuffer(0);
    } else {
      return 0;
    }
  }

  bool disableWriteProtection() {
    uint8_t result = node.writeSingleRegister(0x00FF, 0xAA55);
    return (result == node.ku8MBSuccess);
  }

public:
  Sensor(HardwareSerial &port, uint8_t address) : serialPort(port) {
    serialPort.begin(9600, SERIAL_8N1);  
    node.begin(address, serialPort);  
  }

  float getInstantFlowRate() {
    uint16_t rawA = readRegister(0x003A);
    uint16_t rawB = readRegister(0x003B);

    uint32_t airFlow = (uint32_t)rawA * 65536UL + rawB;
    float flow = airFlow / 10.0;
    float flow_m3 = flow * 0.06;

    return flow_m3;
  }

  float getAccumulatedFlow() {
    uint16_t rawC = readRegister(0x003C);
    uint16_t rawD = readRegister(0x003D);
    uint16_t rawE = readRegister(0x003E);

    float accumulated = (rawC * 65536UL) + (rawD * 100.0) + (rawE / 10.0);
    return accumulated;
  }

  bool resetAccumulatedFlowRate() {
    if (!disableWriteProtection()) return false;
    uint8_t result = node.writeSingleRegister(0x00F2, 0x0001);
    return (result == node.ku8MBSuccess);
  }
};
