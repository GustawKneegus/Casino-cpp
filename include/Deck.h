#pragma once
#include <vector>
#include <random>
#include "Card.h"

class Deck {
private:
    std::vector<Card> cards;
    int numDecks;
    std::mt19937 engine;

public:
    Deck();                 
    Deck(int numDecks);

    void reset();           
    Card draw();
    int size() const;
};