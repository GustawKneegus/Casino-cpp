#pragma once
#include <string>
#include "Player.h"
const int WIN_GOAL = 100000;

class Game {
public:
    virtual ~Game() {}                      

    virtual void play(Player& player) = 0;  
    virtual std::string name() const = 0;
    virtual std::string rules() const = 0;
};