#pragma once
#include <string>
#include "Wallet.h"

class Player {
private:
    std::string name;
    Wallet wallet;  

public:
    Player();
    Player(const std::string& name, int startBalance);

    std::string getName() const;
    void setName(const std::string& newName);

    Wallet& getWallet();              
    const Wallet& getWallet() const;  
};