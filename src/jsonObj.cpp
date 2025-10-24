#include "defines.hpp"
#include "Sensor.hpp"

String createJson(float flowValue, float accumulatedValue) {
    JsonDocument data;
    JsonDocument doc;
    data.clear();
    doc.clear();

    data["flow"] = flowValue;
    data["accumulated_flow"] = accumulatedValue;

    doc["Hospital"] = hospital;
    doc["Data"] = data;
    
    String jsonpronto;
    serializeJson(doc, jsonpronto);

    return jsonpronto;
}