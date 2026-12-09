/*
 * File: include/User.hpp
 * Responsibility: User identity, salted hash check, and wallet balance updates
 * Complexity: O(1) field access and balance mutations
 */
#ifndef USER_HPP
#define USER_HPP

#include <string>
#include <vector>

class User {
private:
    std::string userId;
    std::string username;
    std::string passwordHash;
    double walletBalance;
    double reputationRating;

public:
    User(std::string id, std::string uname, std::string passHash, double balance = 0.0);
    
    std::string getUserId() const;
    std::string getUsername() const;
    double getWalletBalance() const;
    void updateBalance(double amount);
    
    bool verifyPassword(const std::string& inputPassword) const;
};

#endif