#pragma once
#include <iostream>

class Wallet {
private:
    int balance;

public:
    Wallet(); //domyslny                 
    Wallet(int startBalance); //parametryczny

    int getBalance() const;
    void add(int amount);  //operacje na obiektach
    void withdraw(int amount);
    Wallet& operator+=( int amount);
};

std::ostream& operator<<(std::ostream& os, const Wallet& wallet);


