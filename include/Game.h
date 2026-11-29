#pragma once
#include <string>
#include "Player.h"

class Game {
public:
    virtual ~Game() {}                      

    virtual void play(Player& player) = 0;  
    virtual std::string name() const = 0;
    virtual std::string rules() const = 0;
};