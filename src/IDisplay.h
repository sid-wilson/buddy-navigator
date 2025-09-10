#pragma once
#include <Adafruit_SSD1306.h>
#include "IDisplayObserver.h"

class IDisplay : public IDisplayObserver
{
public:
    virtual void init() = 0;
    virtual void clear() = 0;
    virtual void drawArrow(int angleDeg) = 0;
    virtual void drawText(int x, int y, const String& txt) = 0;
    virtual void refresh() = 0;
    virtual ~IDisplay() = default;
};