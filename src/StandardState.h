#pragma once
#include "IState.h"
#include "IDevice.h"
#include "WiFiScanner.h"
#include "IDisplay.h"
#include "SearchingState.h"

class StandardState : public IState
{
    IDevice* _context;
    WiFiScanner& _scanner;
    IDisplay* _display;

public:
    StandardState(IDevice* context, WiFiScanner& scanner, IDisplay* display);
    void enter() override;
    void exit() override;
    void handleButton() override;
    const char* getStateType() const override { return "StandardState"; }
};