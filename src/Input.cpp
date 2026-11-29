#include "Input.h"
#include "Exceptions.h"
#include <iostream>

std::string Input::readName() {
    std::string name;
    std::getline(std::cin, name);
    if (name.empty()) {
        name = "Gracz Anonim";
    }
    return name;
}

int Input::readInt(int min, int max) {
    int value;
    std::cin >> value;
    if (std::cin.fail()){         
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw InvalidInputException();
    }
    std::cin.ignore(10000, '\n'); 
    if (value < min || value > max) {
        throw InvalidInputException();
    }
    return value;
}

int Input::readBet() {
    return readInt(1, 1000000);
}