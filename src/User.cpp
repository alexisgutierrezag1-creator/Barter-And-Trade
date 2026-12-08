#include "../include/User.hpp"

User::User(std::string id, std::string uname, std::string passHash, double balance)
    : userId(id), username(uname), passwordHash(passHash), walletBalance(balance), reputationRating(5.0) {}

std::string User::getUserId() const {
    return userId;
}

std::string User::getUsername() const {
    return username;
}

double User::getWalletBalance() const {
    return walletBalance;
}

void User::updateBalance(double amount) {
    walletBalance += amount;
}

bool User::verifyPassword(const std::string& inputPassword) const {
    return passwordHash == inputPassword;
}