#include "sensor.hpp"

uint16_t Sensor::readRegister(uint16_t reg) {
    uint8_t result = node.readHoldingRegisters(reg, 1);
    if (result == node.ku8MBSuccess) {
        return node.getResponseBuffer(0);
    } else {
        Serial.print("Falha ao ler registrador ");
        Serial.println(reg, HEX);
        return UINT16_MAX;
    }
}

bool Sensor::disableWriteProtection() {
  uint8_t result = node.writeSingleRegister(0x00FF, 0xAA55);
  return (result == node.ku8MBSuccess);
}

Sensor::Sensor(HardwareSerial &port, uint8_t address) : serialPort(port) {
  node.begin(address, serialPort);  
}

float Sensor::getInstantFlowRate() {
  uint16_t rawA = readRegister(0x003A);
  uint16_t rawB = readRegister(0x003B);
  if (rawA == UINT16_MAX && rawB == UINT16_MAX) {
    return NAN;
  } else {
    uint32_t airFlow = ((uint32_t)rawA << 16) | rawB;
    float flow = airFlow / 10.0;
    float flow_m3 = flow * 0.06;

    return flow_m3;
  }
}

float Sensor::getAccumulatedFlow() {
    uint16_t rawC = readRegister(0x003C);
    uint16_t rawD = readRegister(0x003D);
    uint16_t rawE = readRegister(0x003E);
    if (rawC == UINT16_MAX || rawD == UINT16_MAX || rawE == UINT16_MAX) {
      return NAN;
    } else {
      float accumulated = (rawC * 65536UL) + (rawD * 100.0) + (rawE / 10.0);
      return accumulated;
  }
}


bool Sensor::resetAccumulatedFlowRate() {
  if (!disableWriteProtection()) return false;
  uint8_t result = node.writeSingleRegister(0x00F2, 0x0001);
  return (result == node.ku8MBSuccess);
}