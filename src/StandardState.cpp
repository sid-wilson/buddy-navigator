// StandardState.cpp
#include "StandardState.h"

StandardState::StandardState(IDevice* context, WiFiScanner& scanner, IDisplay* display)
    : _context(context), _scanner(scanner), _display(display)
{
}

void StandardState::enter()
{
    _display->onModeChange("Standard mode: chill");
}

void StandardState::exit() {}

void StandardState::handleButton()
{
    _context->setState(new SearchingState(_context, _scanner, _display));
}
