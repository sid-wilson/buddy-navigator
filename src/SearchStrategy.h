#pragma once
#include "ISearchStrategy.h"
#include "WiFiScanner.h"

class SearchStrategy : public ISearchStrategy
{
    WiFiScanner& _scanner;

public:
    SearchStrategy(WiFiScanner& scanner);
    void startSearch() override;
    void stopSearch() override;
};