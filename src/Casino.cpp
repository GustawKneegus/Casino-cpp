#include "Casino.h"
#include "Input.h"
#include "Exceptions.h"
#include <iostream>
#include <utility>

const int START_BALANCE = 1000;

Casino::Casino() : player() {}

Casino::~Casino() {
    for (size_t i = 0; i < games.size(); i++) {
        delete games[i];
    }
}

void Casino::addGame(Game* game) {
    games.push_back(game);
}

void Casino::showMenu() const {
    std::cout << "\n------------------------------------------------------- MENU -------------------------------------------------------\n";
    std::cout << player.getName() << ", saldo: " << player.getWallet() << "\n";
    for (size_t i = 0; i < games.size(); i++) {
        std::cout << "[" << i + 1 << "] " << games[i]->name() << "\n";
    }
    std::cout << "[0] Wyjscie\n> ";
}

void Casino::run() {
    std::cout << "============================================= Witaj w Ca$sha Blancka! =============================================\nPodaj swoje imie: ";
    player = Player(Input::readName(), START_BALANCE);

    while (player.getWallet().getBalance() > 0) {
        showMenu();
        try {
            int choice = Input::readInt(0, static_cast<int>(games.size()));
            if (choice == 0) {
                std::cout << "Do zobaczenia, " << player.getName() << "!\n";
                return;
            }
            Game& game = *games[choice - 1];
            std::cout << "\n================================================ " << game.name() << " ================================================\n \n"
                      << game.rules() << "\n";
            game.play(player);      
        } catch (const InvalidInputException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        } catch (const InsufficientFundsException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        }
    }
    std::cout << "\nDziekujemy za gre i zyczymy Powodzenia nastepnym razem!\n\n";
}