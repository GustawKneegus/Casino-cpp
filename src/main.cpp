#include <iostream>
#include <string>
#include "Player.h"
#include "Exceptions.h"

int main() {
    std::string name;
    std::cout << "Podaj swoje imie: ";
    std::getline(std::cin, name);
    if (name.empty()) {
        name = "Gracz";   
    }

    Player p(name, 1000);
    std::cout << p.getName() << " ma " << p.getWallet() << "\n";

    p.getWallet().add(500);
    std::cout << "Po dodaniu 500: " << p.getWallet() << "\n";

    try {
        p.getWallet().withdraw(5000);
    } catch (const InsufficientFundsException& e) {
        std::cout << "Blad: " << e.what() << "\n";
    }

    try {
        p.getWallet().add(-10);
    } catch (const InvalidInputException& e) {
        std::cout << "Blad: " << e.what() << "\n";
    }

    return 0;
}