// WiFiScanner.cpp
#include "WiFiScanner.h"
#include <ESP8266WiFi.h>
#include <vector>

WiFiScanner::WiFiScanner()
    : _channel(6)
{
}

void WiFiScanner::setChannel(uint8_t ch)
{
    _channel = ch;
}

void WiFiScanner::addObserver(IDisplayObserver* obs)
{
    _observers.push_back(obs);
}

void WiFiScanner::removeObserver(IDisplayObserver* obs)
{
    _observers.erase(std::remove(_observers.begin(), _observers.end(), obs), _observers.end());
}

void WiFiScanner::startSearch()
{
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP(_ownSSID.c_str(), "", 5);
    delay(500);   
}

void WiFiScanner::stopSearch()
{
    delay(5000);
}

void WiFiScanner::setOwnSSID(const String& ssid)
{
    _ownSSID = ssid;
}

void WiFiScanner::scan(int measurements)
{
    int n = WiFi.scanNetworks();
    if (n < 0) return;  // ignore error

    for (int i = 0; i < n; ++i)
    {
        String ssid = WiFi.SSID(i);
        if (ssid.startsWith(ssidPrefix) && ssid != _ownSSID)
        {
            // Take multiple measurements
            long totalRssi = 0;
            for (int j = 0; j < measurements; j++) {
                int rssi = WiFi.RSSI(i);
                totalRssi += rssi;
                delay(50); // Small delay between measurements
            }
            int avgRssi = totalRssi / measurements;
            
            float distance = estimateDistance(avgRssi);
            for (auto* obs : _observers)
                obs->onScanResult(ssid, avgRssi, distance);
            return;          // just one neighbour is enough
        }
    }

    // nothing found
    for (auto* obs : _observers)
        obs->onScanResult("", -127, -1.0);   // special signal
}

float WiFiScanner::estimateDistance(int rssi)
{
    // Log-distance path loss model
    // Constants for 2.4GHz WiFi
    const float measuredPower = -40.0; // RSSI at 1 meter (adjust based on calibration)
    const float pathLossExponent = 4.0; // Free space is 2.0
    
    if (rssi >= measuredPower) {
        return 1.0; // Minimum distance
    }
    
    return pow(10, (measuredPower - rssi) / (10 * pathLossExponent));
}
