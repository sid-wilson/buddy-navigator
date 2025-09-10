#include "Display.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Display::Display()
    : _display(128, 64, &Wire, OLED_RESET)
{
}

void Display::init()
{
    Wire.begin();
    if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println("SSD1306 init FAILED");
    }
    else
    {
        Serial.println("SSD1306 init SUCCESS");
        clear();
    }
}

void Display::clear()
{
    _display.clearDisplay();
}

void Display::drawArrow(int angleDeg)
{
    const int cx = 64, cy = 32, r = 15;
    float rad = angleDeg * PI / 180.0;
    int x2 = cx + (int)(r * cos(rad));
    int y2 = cy + (int)(r * sin(rad));

    _display.drawLine(cx, cy, x2, y2, WHITE);
    float ang1 = rad + PI / 6, ang2 = rad - PI / 6;
    int x3 = x2 + (int)(5 * cos(ang1)), y3 = y2 + (int)(5 * sin(ang1));
    int x4 = x2 + (int)(5 * cos(ang2)), y4 = y2 + (int)(5 * sin(ang2));
    _display.drawLine(x2, y2, x3, y3, WHITE);
    _display.drawLine(x2, y2, x4, y4, WHITE);
}

void Display::drawText(int x, int y, const String& txt)
{
    _display.setCursor(x, y);
    _display.setTextSize(1);
    _display.setTextColor(WHITE);
    _display.print(txt);
}

void Display::drawHeader(const String& line1, const String& line2)
{
    Serial.println(line1);
    Serial.println(line2);
    drawText(0, 0, line1);
    drawText(0, 10, line2);
}

void Display::drawContent(const String& line1, const String& line2, const String& line3)
{
    Serial.println(line1);
    Serial.println(line2);
    Serial.println(line3);
    drawText(0, 20, line1);
    drawText(0, 30, line2);
    drawText(0, 40, line3);
}

void Display::refresh()
{
    _display.display();
}

void Display::onScanResult(const String& ssid, int rssi, float distance)
{
    clear();
    drawHeader("FOUND: " + ssid, "RSSI: " + String(rssi) + " dBm");
    drawContent("DIST: " + String(distance, 1) + " m", "", "");
    int fakeAngle = random(0, 360);
    drawArrow(fakeAngle);
    refresh();
}

void Display::onModeChange(const String& mode)
{
    clear();
    drawHeader(mode, "");
    refresh();
}