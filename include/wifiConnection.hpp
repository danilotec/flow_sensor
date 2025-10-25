class  WifiConnection {
    private:
    const char* ssid;   
    const char* password;
public:
    WifiConnection(const char* ssid, const char* password);
    void initWiFi();
    void reconnectWiFi();   
    bool isConnected();
};  