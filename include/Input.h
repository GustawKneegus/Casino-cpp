#pragma once
#include <string>

class Input {
public:
    static std::string readName();
    static int readInt(int min, int max);
    static int readBet();
};