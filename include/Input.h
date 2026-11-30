#pragma once
#include <string>
#include "Wallet.h"

class Input {
public:
    static std::string readName();
    static int readInt(int min, int max);
    static int readBet(const Wallet& wallet);
    static bool readPlayAgain();
};