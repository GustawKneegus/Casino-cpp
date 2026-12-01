#include "Hand.h"

Hand::Hand() : bet(0) {}

Hand::Hand(int bet) : bet(bet) {}

Hand& Hand::operator+=(const Card& card) {
    cards.push_back(card);
    return *this;
}

int Hand::getBet() const {
    return bet;
}

void Hand::doubleBet() {
    bet *= 2;
}

int Hand::size() const {
    return static_cast<int>(cards.size());
}

const Card& Hand::getCard(int index) const {
    return cards[index];
}

Card Hand::removeLast() {
    Card card = cards.back();
    cards.pop_back();
    return card;
}

int Hand::value() const {
    int total = 0;
    int aces = 0;
    for (size_t i = 0; i < cards.size(); i++) {
        total += cards[i].getValue();       
        if (cards[i].getRank() == 1) {
            aces++;
        }
    }
    while (total > 21 && aces > 0) {      
        total -= 10;
        aces--;
    }
    return total;
}

bool Hand::isBust() const {
    return value() > 21;
}

bool Hand::isBlackjack() const {
    return cards.size() == 2 && value() == 21;
}

bool Hand::canSplit() const {
    return cards.size() == 2 && cards[0].getValue() == cards[1].getValue();
}

std::ostream& operator<<(std::ostream& os, const Hand& hand) {
    for (int i = 0; i < hand.size(); i++) {
        os << hand.getCard(i) << " ";
    }
    os << "(wartosc: " << hand.value() << ")";
    return os;
}