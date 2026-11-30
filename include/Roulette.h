#pragma once
#include <random>
#include <string>
#include "Game.h"

class Roulette : public Game {
private:
    std::mt19937 engine;       

    int spin();                             
    bool isRed(int number) const;
    std::string colorName(int number) const;
    void playRound(Player& player); 

public:
    Roulette();

    void play(Player& player) override;
    std::string name() const override;
    std::string rules() const override;
};