#include <Arduino.h>
#include <Wire.h>
#include <ESP8266WiFi.h>
#include <Adafruit_SSD1306.h>
#include "src/Display.h"
#include "src/WiFiScanner.h"
#include "src/SearchStrategy.h"
#include "src/StandardState.h"
#include "src/SearchingState.h"
#include "src/IState.h"
#include "src/IDevice.h"

// Pin definitions
#define LED_PIN 2
#define BTN_PIN 0

class Device : public IDevice {
    Display* _display;
    WiFiScanner* _scanner;
    SearchStrategy* _strategy;
    IState* _state;
    String ownSSID;

public:
    Device()
        : _display(new Display()),
          _scanner(new WiFiScanner()),
          _strategy(new SearchStrategy(*_scanner)),
          _state(nullptr)
    {
    }

    ~Device()
    {
        delete _state;
        delete _strategy;
        delete _scanner;
        delete _display;
    }

    void setup()
    {
        // Own SSID
        String mac = WiFi.macAddress();
        ownSSID = String(WiFiScanner::ssidPrefix) + mac.substring(9, 15);
        ownSSID.replace(':', '_');
        _scanner->setOwnSSID(ownSSID);
        _scanner->startSearch();

        _display->init();
        _state = new StandardState(this, *_scanner, _display);
        _state->enter();
    }

    void loop()
    {
        // debounce
        static unsigned long lastBtn = 0;
        if (digitalRead(BTN_PIN) == LOW &&  // Changed from HIGH to LOW for INPUT_PULLUP
            millis() - lastBtn > 200)
        {
            lastBtn = millis();
            Serial.println("Button pressed");  // Add debug output
            digitalWrite(LED_PIN, !digitalRead(LED_PIN));  // Toggle LED for feedback
            _state->handleButton();
        }

        // scan only when in Searching state
        if (_state && strcmp(_state->getStateType(), "SearchingState") == 0)
        {
            _scanner->scan(10); // 5 измерений для усреднения
        }
    }

    void setState(IState* newState)
    {
        if (_state) _state->exit();
        delete _state;
        _state = newState;
        if (_state) _state->enter();
    }
};

Device device;

void setup() {
    pinMode(LED_PIN, OUTPUT);
    pinMode(BTN_PIN, INPUT_PULLUP);
    digitalWrite(LED_PIN, LOW);

    Serial.begin(9600);
    device.setup();
}

void loop() {
    device.loop();
}
