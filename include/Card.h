#pragma once
#include <iostream>

class Card {
private:
    int rank;   // 1 = As, 2-10, 11 = J, 12 = Q, 13 = K
    int suit;   // 0 = pik, 1 = kier, 2 = karo, 3 = trefl

public:
    Card();
    Card(int rank, int suit);

    int getRank() const;
    int getSuit() const;
    int getValue() const;   
};

std::ostream& operator<<(std::ostream& os, const Card& card);