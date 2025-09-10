#pragma once
#include "IDisplay.h"
#include "ISearchStrategy.h"
#include "IState.h"

class IDevice
{
public:
    virtual void setup()  = 0;
    virtual void loop()   = 0;
    virtual void setState(IState* newState) = 0;
    virtual ~IDevice() = default;
};