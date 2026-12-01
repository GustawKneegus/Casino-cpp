#include "Blackjack.h"
#include "Input.h"
#include "Exceptions.h"
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

// Funkcje pomocnicze tylko do rysowania - nie naleza do klasy Blackjack,
namespace {


const char* SUITS[4] = {"♠", "♥", "♦", "♣"};
const char* RANKS[13] = {"A", "2", "3", "4", "5", "6", "7",
                         "8", "9", "10", "J", "Q", "K"};

void shortPause() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
}


void printCards(const Hand& hand, bool hideSecond) {
    std::string rows[5];                      
    for (int i = 0; i < hand.size(); i++) {
        rows[0] += "+-----+ ";
        rows[4] += "+-----+ ";

        if (hideSecond && i == 1) {
            for (int r = 1; r <= 3; r++) {
                rows[r] += "|#####| ";
            }
            continue;
        }

        const Card& card = hand.getCard(i);
        std::string rank = RANKS[card.getRank() - 1];
        std::string gap(5 - rank.size(), ' ');

        rows[1] += "|" + rank + gap + "| ";
        rows[2] += std::string("|  ") + SUITS[card.getSuit()] + "  | ";
        rows[3] += "|" + gap + rank + "| ";
    }
    for (int r = 0; r < 5; r++) {
        std::cout << "  " << rows[r] << "\n";
    }
}

void showPlayer(const Hand& hand) {
    std::cout << "Ty (stawka: " << hand.getBet() << " zł):\n";
    printCards(hand, false);
    std::cout << "  Razem: " << hand.value() << "\n";
}

} // namespace

Blackjack::Blackjack() : deck(6) {}

std::string Blackjack::name() const {
    return "Blackjack";
}

std::string Blackjack::rules() const {
    return "\n6 talii, tasowanie przed kazdym rozdaniem.\n Blackjack placi 3:2.\n"
           "Krupier dobiera do 17.\n Double: tylko na 2 kartach.\n"
           "Split: pary o rownej wartosci (jeden split na rozdanie).\n";
}

void Blackjack::showDealer(const Hand& dealer, bool hideHole) const {
    std::cout << "Krupier:\n";
    printCards(dealer, hideHole);
    if (hideHole) {
        std::cout << "  Razem: ?\n";
    } else {
        std::cout << "  Razem: " << dealer.value();
        if (dealer.isBust()) {
            std::cout << "  PRZEKROCZYL 21!";
        }
        std::cout << "\n";
    }
}

int Blackjack::askAction(bool canDouble, bool canSplit) const {
    while (true) {
        std::cout << "[1] Hit  [2] Stand";
        if (canDouble) {
            std::cout << "  [3] Double";
        }
        if (canSplit) {
            std::cout << "  [4] Split";
        }
        std::cout << "\n> ";
        try {
            int action = Input::readInt(1, 4);
            if ((action == 3 && !canDouble) || (action == 4 && !canSplit)) {
                throw InvalidInputException();
            }
            return action;
        } catch (const InvalidInputException& e) {
            std::cout << "Blad: " << e.what() << "\n";
        }
    }
}

void Blackjack::playRound(Player& player) {
    int bet = Input::readBet(player.getWallet());
    player.getWallet().withdraw(bet);

    deck.reset();

    std::vector<Hand> hands;
    hands.push_back(Hand(bet));
    Hand dealer;

    hands[0] += deck.draw();
    dealer += deck.draw();
    hands[0] += deck.draw();
    dealer += deck.draw();

    std::cout << "\n=====================================================\n";
    showDealer(dealer, true);
    std::cout << "-----------------------------------------------------\n";

    if (hands[0].isBlackjack()) {
        showPlayer(hands[0]);
        int payout = bet + (bet * 3 + 1) / 2;   
        std::cout << "BLACKJACK! Natychmiastowa wyplata 3:2: "
                  << payout << " zł\n";
        player.getWallet() += payout;
        return;
    }

    if (dealer.isBlackjack()) {
        showPlayer(hands[0]);
        std::cout << "-----------------------------------------------------\n";
        showDealer(dealer, false);
        std::cout << "Krupier ma blackjacka. Przegrana: " << bet << " zł\n";
        return;
    }

    for (size_t i = 0; i < hands.size(); i++) {
        if (hands.size() > 1) {
            std::cout << "\n--- Reka " << i + 1 << " z " << hands.size() << " ---\n";
            showDealer(dealer, true);
        }

        bool done = false;
        while (!done) {
            Hand& hand = hands[i];

            if (hands.size() > 1) {
                for (size_t j = 0; j < hands.size(); j++) {
                    if (j != i) {
                        std::cout << "  Reka " << j + 1 << ": " << hands[j] << "\n";
                    }
                }
                std::cout << ">> Reka " << i + 1 << " z " << hands.size()
                          << " (aktywna)\n";
            }
            showPlayer(hand);

            if (hand.value() >= 21) {
                if (hand.isBust()) {
                    std::cout << "Przekroczyles 21!\n";
                }
                break;
            }

            bool canDouble = hand.size() == 2 &&
                player.getWallet().getBalance() >= hand.getBet();
            bool canSplit = hand.canSplit() && hands.size() == 1 &&
                player.getWallet().getBalance() >= hand.getBet();

            int action = askAction(canDouble, canSplit);

            if (action == 1) {
                hand += deck.draw();
            } else if (action == 2) {
                done = true;
            } else if (action == 3) {
                player.getWallet().withdraw(hand.getBet());
                hand.doubleBet();
                hand += deck.draw();
                std::cout << "Podwajasz stawke.\n";
                showPlayer(hand);
                done = true;
            } else {
                player.getWallet().withdraw(hand.getBet());
                Card second = hand.removeLast();
                Hand newHand(hand.getBet());
                newHand += second;
                hand += deck.draw();
                newHand += deck.draw();
                hands.insert(hands.begin() + i + 1, newHand);
                std::cout << "Split! Rozdzielasz pare na dwie rece.\n";
            }
        }
    }

    bool anyAlive = false;
    for (size_t i = 0; i < hands.size(); i++) {
        if (!hands[i].isBust()) {
            anyAlive = true;
        }
    }

    std::cout << "\n-----------------------------------------------------\n";
    std::cout << "Krupier odkrywa karty...\n";
    shortPause();
    showDealer(dealer, false);
    if (anyAlive) {
        while (dealer.value() < 17) {
            shortPause();
            dealer += deck.draw();
            std::cout << "\nKrupier dobiera karte:\n";
            showDealer(dealer, false);
        }
    }
    std::cout << "-----------------------------------------------------\n";

    for (size_t i = 0; i < hands.size(); i++) {
        const Hand& hand = hands[i];
        int handBet = hand.getBet();
        std::string label = "";
        if (hands.size() > 1) {
            label = "Reka " + std::to_string(i + 1) + ": ";
        }

        if (hand.isBust()) {
            std::cout << label << "Przegrana. Tracisz " << handBet << " zł\n";
        } else if (dealer.isBust() || hand.value() > dealer.value()) {
            std::cout << label << "WYGRANA! Wyplata: " << handBet * 2 << " zł\n";
            player.getWallet() += handBet * 2;
        } else if (hand.value() == dealer.value()) {
            std::cout << label << "Remis. Zwrot stawki: " << handBet << " zł\n";
            player.getWallet() += handBet;
        } else {
            std::cout << label << "Przegrana. Tracisz " << handBet << " zł\n";
        }
    }
    std::cout << "=====================================================\n";
}

void Blackjack::play(Player& player) {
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
            std::cout << "\nNie masz juz srodkow.\n";
            return;
        }
         if (player.getWallet().getBalance() >= WIN_GOAL) {
            return;     
        }
        atTable = Input::readPlayAgain();
    }
}
