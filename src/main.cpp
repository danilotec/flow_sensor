#include "Sensor.hpp"
#include "jsonObj.hpp"
#include "wifiConnection.hpp"

Sensor sensor(Serial2, 1);
WifiConnection wifi("SEU_SSID", "SUA_SENHA");

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // RX=16, TX=17

  wifi.initWiFi();
}

void loop() {
  float flow = sensor.getInstantFlowRate();
  float total = sensor.getAccumulatedFlow();


  Serial.print("Vazão Instantânea: ");
  Serial.print(flow);
  Serial.println(" m³/min");

  Serial.print("Fluxo Acumulado: ");
  Serial.println(total);

  String json = createJson(flow, total);
  Serial.println(json);

  if (!wifi.isConnected()) {
    wifi.reconnectWiFi();
  }

  delay(2000);
}
