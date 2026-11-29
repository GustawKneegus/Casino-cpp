#pragma once

class InsufficientFundsException {
public:
    const char* what() const { return "Za malo srodkow na koncie."; }
};

class InvalidInputException {
public:
    const char* what() const { return "Nieprawidlowa wartosc lub wybor."; }
};
