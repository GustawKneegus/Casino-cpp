#pragma once
#include <string>
#include "Game.h"
#include "Deck.h"
#include "Hand.h"

class Blackjack : public Game {
private:
    Deck deck;

    void playRound(Player& player);
    int askAction(bool canDouble, bool canSplit) const;
    void showDealer(const Hand& dealer, bool hideHole) const;

public:
    Blackjack();

    void play(Player& player) override;
    std::string name() const override;
    std::string rules() const override;
};