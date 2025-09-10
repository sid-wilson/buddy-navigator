#pragma once
#include <Arduino.h>
#include "IDisplayObserver.h"

class ISearchStrategy
{
public:
    virtual void startSearch() = 0;
    virtual void stopSearch()  = 0;
    virtual ~ISearchStrategy() = default;
};