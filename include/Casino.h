#pragma once
#include <vector>
#include <memory>
#include "Game.h"
#include "Player.h"

class Casino {
private:
    std::vector<Game*> games;   
    Player player;

    void showMenu() const;

public:
    Casino();
    ~Casino();
    Casino(const Casino&) = delete;
    Casino& operator=(const Casino&) = delete;

    void addGame(Game* game);
    void run();
};