#pragma once
#include <vector>
#include <memory>
#include "Game.h"
#include "Player.h"

class Casino {
private:
    std::vector<std::unique_ptr<Game>> games;   
    Player player;

    void showMenu() const;

public:
    Casino();
    void addGame(std::unique_ptr<Game> game);
    void run();
};