#include "Card.h"

Card::Card() : rank(1), suit(0) {}

Card::Card(int rank, int suit) : rank(rank), suit(suit) {}

int Card::getRank() const {
    return rank;
}

int Card::getSuit() const {
    return suit;
}

int Card::getValue() const {
    if (rank == 1) {
        return 11;
    }
    if (rank >= 10) {
        return 10;
    }
    return rank;
}

std::ostream& operator<<(std::ostream& os, const Card& card) {
    const char* ranks[13] = {"A", "2", "3", "4", "5", "6", "7","8", "9", "10", "J", "Q", "K"};
    const char* suits[4] = {"pik", "kier", "karo", "trefl"};
    os << "[" << ranks[card.getRank() - 1] << " " << suits[card.getSuit()] << "]";
    return os;
}