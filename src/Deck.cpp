#include "Deck.h"
#include <algorithm>

Deck::Deck() : numDecks(6), engine(std::random_device{}()) {
    reset();
}

Deck::Deck(int numDecks) : numDecks(numDecks), engine(std::random_device{}()) {
    reset();
}

void Deck::reset() {
    cards.clear();
    for (int d = 0; d < numDecks; d++) {
        for (int suit = 0; suit < 4; suit++) {
            for (int rank = 1; rank <= 13; rank++) {
                cards.push_back(Card(rank, suit));
            }
        }
    }
    std::shuffle(cards.begin(), cards.end(), engine);
}

Card Deck::draw() {
    if (cards.empty()) {
        reset();
    }
    Card card = cards.back();
    cards.pop_back();
    return card;
}

int Deck::size() const {
    return static_cast<int>(cards.size());
}