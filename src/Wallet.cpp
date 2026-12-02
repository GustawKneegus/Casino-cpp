#include "Wallet.h"
#include "Exceptions.h"

Wallet::Wallet() : balance(0) {}

Wallet::Wallet(int startBalance) : balance(startBalance) {
    if (startBalance < 0) {
        throw InvalidInputException();
    }
}

int Wallet::getBalance() const {
    return balance;
}

void Wallet::add(int amount) {
    if (amount <= 0) {
        throw InvalidInputException();
    }
    balance += amount;
}

void Wallet::withdraw(int amount) {  //obsluga wyjatkow
    if (amount <= 0) {
        throw InvalidInputException();
    }
    if (amount > balance) {
        throw InsufficientFundsException();
    }
    balance -= amount;
}

std::ostream& operator<<(std::ostream& os, const Wallet& wallet) {
    os << wallet.getBalance() << " zl";
    return os;
}

Wallet& Wallet::operator+=(int amount) {
    add(amount);
    return *this;
}

