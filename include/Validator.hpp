/*
 * File: include/Validator.hpp
 * Responsibility: <regex> validation for currency codes, tracking numbers, and IDs
 * Complexity: O(k) where k is input string length
 */
#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include <string>

class Validator {
public:
    static bool isValidCurrencyCode(const std::string& code);
    static bool isValidTrackingNumber(const std::string& tracking);
    static bool isValidId(const std::string& id);
};

#endif