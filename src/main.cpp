#include <memory>
#include "Casino.h"
#include "Roulette.h"

int main() {
    Casino casino;
    casino.addGame(std::make_unique<Roulette>());
    casino.run();
    return 0;
}