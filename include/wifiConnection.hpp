class  WifiConnection {
public:
    WifiConnection(const char* ssid, const char* password);
    void initWiFi();
    void reconnectWiFi();   
    bool isConnected();
};  