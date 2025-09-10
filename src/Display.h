#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include "IDisplay.h"
#include "IDisplayObserver.h"

#define OLED_RESET -1  // Reset pin # (or -1 if sharing Arduino reset pin)

class Display : public IDisplay
{
    Adafruit_SSD1306 _display;

public:
    Display();
    
    // IDisplay methods
    void init() override;
    void clear() override;
    void drawArrow(int angleDeg) override;
    void drawText(int x, int y, const String& txt) override;
    void refresh() override;
    
    // New display methods
    void drawHeader(const String& line1, const String& line2);
    void drawContent(const String& line1, const String& line2, const String& line3);
    
    // IDisplayObserver methods
    void onScanResult(const String& ssid, int rssi, float distance) override;
    void onModeChange(const String& mode) override;
};