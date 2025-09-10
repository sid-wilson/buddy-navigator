#pragma once
#include <Adafruit_GFX.h>

class IDisplayObserver
{
public:
    virtual void onScanResult(const String& ssid, int rssi, float distance) = 0;
    virtual void onModeChange(const String& mode)                 = 0;
    virtual ~IDisplayObserver() = default;
};