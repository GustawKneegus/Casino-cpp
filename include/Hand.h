#pragma once
#include <vector>
#include <iostream>
#include "Card.h"

class Hand {
private:
    std::vector<Card> cards;
    int bet;

public:
    Hand();
    Hand(int bet);

    Hand& operator+=(const Card& card);    

    int getBet() const;
    void doubleBet();
    int size() const;
    const Card& getCard(int index) const;
    Card removeLast();                      

    int value() const;                      
    bool isBust() const;
    bool isBlackjack() const;
    bool canSplit() const;
};

std::ostream& operator<<(std::ostream& os, const Hand& hand);