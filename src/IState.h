#pragma once
#include "ISearchStrategy.h"

class IState
{
public:
    virtual void enter()    = 0;
    virtual void exit()     = 0;
    virtual void handleButton() = 0;      // кнопка FLASH
    virtual const char* getStateType() const = 0;
    virtual ~IState() = default;
};