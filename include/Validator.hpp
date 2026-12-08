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