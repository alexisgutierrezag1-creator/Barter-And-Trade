/*
 * File: src/Validator.cpp
 * Responsibility: <regex> validation for currency codes, tracking numbers, and IDs
 * Complexity: O(k) where k is input string length
 */
#include "../include/Validator.hpp"
#include <regex>

bool Validator::isValidCurrencyCode(const std::string& code) {
    // 3 uppercase letters (e.g., USD, EUR, CAD) or 3-4 uppercase letters for common crypto/tokens
    static const std::regex currencyPattern(R"(^[A-Z]{3,4}$)");
    return std::regex_match(code, currencyPattern);
}

bool Validator::isValidTrackingNumber(const std::string& tracking) {
    // Alphanumeric tracking ID between 8 and 22 characters (common carrier formats)
    static const std::regex trackingPattern(R"(^[A-Za-z0-9]{8,22}$)");
    return std::regex_match(tracking, trackingPattern);
}

bool Validator::isValidId(const std::string& id) {
    // Prefix letter followed by 3 to 6 digits (e.g., U001, L0042)
    static const std::regex idPattern(R"(^[A-Za-z][0-9]{3,6}$)");
    return std::regex_match(id, idPattern);
}