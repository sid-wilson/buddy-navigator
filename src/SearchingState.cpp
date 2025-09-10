// SearchingState.cpp
#include "SearchingState.h"

SearchingState::SearchingState(IDevice* context, WiFiScanner& scanner, IDisplay* display)
    : _context(context), _scanner(scanner), _display(display)
{
}

void SearchingState::enter()
{
    _scanner.addObserver(_display);  // дисплей подписывается
    _display->onModeChange("SEARCHING ON");
}

void SearchingState::exit()
{
    _scanner.stopSearch();
    _scanner.removeObserver(_display);
}

void SearchingState::handleButton()
{
    _context->setState(new StandardState(_context, _scanner, _display));
}
