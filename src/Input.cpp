#include "Input.h"
#include "Exceptions.h"
#include <iostream>
#include "Wallet.h"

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

int Input::readBet(const Wallet& wallet) {
    std::cout << "\nTwoje aktualne saldo: " << wallet << "\n";
    std::cout << "Stawka zakladu: ";
    return readInt(1, 1000000);
}

bool Input::readPlayAgain() {
    while (true) {
        std::cout << "\n[1] Postaw kolejny zaklad\n"
                  << "[2] Odejdz od stolu\n> ";
        try {
            return readInt(1, 2) == 1;
        } catch (const InvalidInputException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        }
    }
}