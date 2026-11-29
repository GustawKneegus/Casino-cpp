#pragma once
#include <iostream>

class Wallet {
private:
    int balance;

public:
    Wallet();                  
    Wallet(int startBalance); 

    int getBalance() const;
    void add(int amount);
    void withdraw(int amount);
    Wallet& operator+=( int amount);
};

std::ostream& operator<<(std::ostream& os, const Wallet& wallet);


