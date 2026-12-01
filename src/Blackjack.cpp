#include "Blackjack.h"
#include "Input.h"
#include "Exceptions.h"
#include <iostream>
#include <vector>
#include <string>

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
    if (hideHole) {
        std::cout << "Krupier: " << dealer.getCard(0) << " [?]\n";
    } else {
        std::cout << "Krupier: " << dealer << "\n";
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

    std::cout << "\n";
    showDealer(dealer, true);
    


    if (hands[0].isBlackjack()) {
        int payout = bet + bet * 3 / 2;
        std::cout << "BLACKJACK! Natychmiastowa wyplata 3:2: "
                  << payout << " zl\n";
        player.getWallet() += payout;
        return;
    }

    if (dealer.isBlackjack()) {
        showDealer(dealer, false);
        std::cout << "Krupier ma blackjacka. Przegrana: " << bet << " zl\n";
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
            std::cout << "Twoja reka: " << hand << "\n";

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
                std::cout << "Podwajasz stawke. Twoja reka: " << hand << "\n";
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
    std::cout << "\n";
    if (anyAlive) {
        while (dealer.value() < 17) {
            dealer += deck.draw();
        }
    }
    showDealer(dealer, false);


    for (size_t i = 0; i < hands.size(); i++) {
        const Hand& hand = hands[i];
        int handBet = hand.getBet();
        std::string label = "";
        if (hands.size() > 1) {
            label = "Reka " + std::to_string(i + 1) + ": ";
        }

        if (hand.isBust()) {
            std::cout << label << "Przegrana. Tracisz " << handBet << " zl\n";
        } else if (dealer.isBust() || hand.value() > dealer.value()) {
            std::cout << label << "WYGRANA! Wyplata: " << handBet * 2 << " zl\n";
            player.getWallet() += handBet * 2;
        } else if (hand.value() == dealer.value()) {
            std::cout << label << "Remis. Zwrot stawki: " << handBet << " zl\n";
            player.getWallet() += handBet;
        } else {
            std::cout << label << "Przegrana. Tracisz " << handBet << " zl\n";
        }
    }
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
        atTable = Input::readPlayAgain();
    }
}