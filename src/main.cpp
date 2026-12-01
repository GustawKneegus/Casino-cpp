#include "Casino.h"
#include "Roulette.h"
#include "Blackjack.h"

int main() {
    Casino casino;
    casino.addGame(new Roulette());
    casino.addGame(new Blackjack());
    casino.run();
    return 0;
}