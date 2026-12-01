#include "Roulette.h"
#include "Input.h"
#include "Exceptions.h"
#include <iostream>

Roulette::Roulette() : engine(std::random_device{}()) {}

int Roulette::spin() {
    std::uniform_int_distribution<int> dist(0, 36);
    return dist(engine);
}

bool Roulette::isRed(int number) const {
    const int red[18] = {1, 3, 5, 7, 9, 12, 14, 16, 18,
                         19, 21, 23, 25, 27, 30, 32, 34, 36};
    for (int i = 0; i < 18; i++) {
        if (red[i] == number) {
            return true;
        }
    }
    return false;
}

std::string Roulette::colorName(int number) const {
    if (number == 0) {
        return "zielone";
    }
    return isRed(number) ? "czerwone" : "czarne";
}

std::string Roulette::name() const {
    return "Ruletka europejska";
}

std::string Roulette::rules() const {
    return "Jedno zero. Zero przegrywa wszystko poza zakladem na 0.\n"
           "Liczba x36, kolor x2, parzyste/nieparzyste x2, niskie/wysokie x2, tuzin x3.";
}

void Roulette::playRound(Player& player) {
    std::cout << "\nRodzaj zakladu:\n"
              << "[1] Liczba (0-36)\n"
              << "[2] Kolor\n"
              << "[3] Parzyste / Nieparzyste\n"
              << "[4] Tuzin\n"
              << "[5] Niskie / Wysokie\n> ";
    int type = Input::readInt(1, 5);

    int pick = 0;
    int multiplier = 0;

    switch (type) {
    case 1:
        std::cout << "Podaj liczbe (0-36): ";
        pick = Input::readInt(0, 36);
        multiplier = 36;
        break;
    case 2:
        std::cout << "[1] Czerwone  [2] Czarne\n> ";
        pick = Input::readInt(1, 2);
        multiplier = 2;
        break;
    case 3:
        std::cout << "[1] Parzyste  [2] Nieparzyste\n> ";
        pick = Input::readInt(1, 2);
        multiplier = 2;
        break;
    case 4:
        std::cout << "[1] 1-12  [2] 13-24  [3] 25-36\n> ";
        pick = Input::readInt(1, 3);
        multiplier = 3;
        break;
    case 5:
        std::cout << "[1] Niskie (1-18)  [2] Wysokie (19-36)\n> ";
        pick = Input::readInt(1, 2);
        multiplier = 2;
        break;
    }

    int bet = Input::readBet(player.getWallet());   
    player.getWallet().withdraw(bet);
    

    int result = spin();
    std::cout << "\n ======================================= wynik zakladu =======================================\n                                    Kulka wpada na: " << result
              << " (" << colorName(result) << ")\n";

    bool win = false;
    switch (type) {
    case 1:
        win = (result == pick);
        break;
    case 2:
        win = (result != 0) && ((pick == 1) == isRed(result));
        break;
    case 3:
        win = (result != 0) && ((pick == 1) == (result % 2 == 0));
        break;
    case 4:
        win = (result != 0) && ((result - 1) / 12 == pick - 1);
        break;
    case 5:
        win = (result != 0) && ((pick == 1) == (result <= 18));
        break;
    }

    if (win) {
        int payout = bet * multiplier;
        player.getWallet() += payout;
        std::cout << "WYGRANA! Wyplata: " << payout << " zl\n";
    } else {
        std::cout << "Przegrana. Tracisz " << bet << " zl\n";
    }
}

void Roulette::play(Player& player) {
    bool atTable = true;
    while (atTable) {
        try {
            playRound(player);
        } catch (const InvalidInputException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        } catch (const InsufficientFundsException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        }

        if (player.getWallet().getBalance() == 0) {
            std::cout << "\nSaldo wynosi 0 zl. Moze czas do domu..\n";
            return;
        }
        atTable = Input::readPlayAgain();
    }
}
    