// SearchStrategy.cpp
#include "SearchStrategy.h"

SearchStrategy::SearchStrategy(WiFiScanner& scanner)
    : _scanner(scanner)
{
}

void SearchStrategy::startSearch()
{
    _scanner.startSearch();
}

void SearchStrategy::stopSearch()
{
    _scanner.stopSearch();
}
