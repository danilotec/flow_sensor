#include "defines.hpp"

class WifiConnection {
private:
    const char* ssid;
    const char* password;

public:
    WifiConnection(const char* ssid, const char* password)
        : ssid(ssid), password(password) {}

    void initWiFi() {
        delay(10);
        Serial.println("------ Conexao Wi-Fi ------");
        Serial.print("Conectando-se na rede: ");
        Serial.println(ssid);
        Serial.println("Aguarde...");

        reconnectWiFi();
    }

    void reconnectWiFi() {
        if (WiFi.status() == WL_CONNECTED)
            return;

        WiFi.begin(ssid, password);

        int tentativas = 0;
        while (WiFi.status() != WL_CONNECTED && tentativas < 30) {
            delay(500);
            Serial.print(".");
            tentativas++;
        }

        if (WiFi.status() == WL_CONNECTED) {
            Serial.println("\nConectado com sucesso!");
            Serial.print("IP obtido: ");
            Serial.println(WiFi.localIP());
        } else {
            Serial.println("\nFalha ao conectar no Wi-Fi!");
        }
    }

    bool isConnected() {
        return WiFi.status() == WL_CONNECTED;
    }
};

