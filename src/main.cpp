#include "Casino.h"
#include "Roulette.h"
#include "Blackjack.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Casino casino;
    casino.addGame(new Roulette());
    casino.addGame(new Blackjack());
    casino.run();
    return 0;
}