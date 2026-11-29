#include <iostream>
#include <memory>
#include "Casino.h"
#include "Input.h"

class TestGame : public Game {
public:
    void play(Player& player) override {
        std::cout << "Postaw zaklad: ";
        int bet = Input::readBet();
        player.getWallet().withdraw(bet); 
        player.getWallet().add(10); 
        std::cout << "Przegrales " << bet << " zl.\n";
        std::cout << "Otrzymujesz 10 zl pocieszenia. Nowe saldo: " << player.getWallet() << "\n";
    }
    std::string name() const override { return "Gra testowa"; }
    std::string rules() const override { return "Stawiasz i zawsze przegrywasz."; }
};

int main() {
    Casino casino;
    casino.addGame(std::make_unique<TestGame>());
    casino.run();
    return 0;
}