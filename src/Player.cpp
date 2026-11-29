#include "Player.h"

Player::Player() : name("Gracz"), wallet() {}

Player::Player(const std::string& name, int startBalance)
    : name(name), wallet(startBalance) {}

std::string Player::getName() const {
    return name;
}

void Player::setName(const std::string& newName) {
    name = newName;
}

Wallet& Player::getWallet() {
    return wallet;
}

const Wallet& Player::getWallet() const {
    return wallet;
}