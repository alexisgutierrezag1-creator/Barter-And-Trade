/*
 * File: include/Security.hpp
 * Responsibility: Salted 64-bit hash and rolling-key XOR cipher
 * Complexity: O(m) time / O(m) output space where m is byte length
 */
#ifndef SECURITY_HPP
#define SECURITY_HPP

#include <string>
#include <cstdint>

class Security {
public:
    // Produces a deterministic hex digest combining salt + input (for password verification & receipts)
    static std::string hashWithSalt(const std::string& input, const std::string& salt);

    // Symmetric cipher (XOR + rolling key schedule) for encrypting/decrypting sensitive records at rest
    static std::string xorCipher(const std::string& data, const std::string& key);
};

#endif