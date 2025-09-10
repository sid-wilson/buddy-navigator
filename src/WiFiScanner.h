#pragma once
#include "IDisplayObserver.h"
#include <ESP8266WiFi.h>
#include <vector>
#include <String.h>

class WiFiScanner {
    uint8_t _channel;
    std::vector<IDisplayObserver*> _observers;
    String _ownSSID;
public:
    static constexpr const char* ssidPrefix = "Buddy_";

public:
    WiFiScanner();
    
    void setChannel(uint8_t ch);
    void addObserver(IDisplayObserver* obs);
    void removeObserver(IDisplayObserver* obs);
    void startSearch();
    void stopSearch();
    void setOwnSSID(const String& ssid);
    void scan(int measurements = 1);

private:
    float estimateDistance(int rssi);
};