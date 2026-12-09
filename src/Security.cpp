/*
 * File: src/Security.cpp
 * Responsibility: Salted 64-bit hash and rolling-key XOR cipher
 * Complexity: O(m) time / O(m) output space where m is byte length
 */
#include "../include/Security.hpp"
#include <sstream>
#include <iomanip>

std::string Security::hashWithSalt(const std::string& input, const std::string& salt) {
    // 64-bit FNV-1a avalanche mix over salt + delimiter + input
    uint64_t hash = 14695981039346656037ULL;
    const uint64_t prime = 1099511628211ULL;

    std::string combined = salt + ":" + input;
    for (unsigned char ch : combined) {
        hash ^= static_cast<uint64_t>(ch);
        hash *= prime;
        hash ^= (hash >> 29);
    }

    std::ostringstream oss;
    oss << std::hex << std::setfill('0') << std::setw(16) << hash;
    return oss.str();
}

std::string Security::xorCipher(const std::string& data, const std::string& key) {
    if (key.empty()) {
        return data;
    }

    std::string output = data;
    for (size_t i = 0; i < data.size(); ++i) {
        unsigned char k = static_cast<unsigned char>(key[i % key.size()]);
        k = static_cast<unsigned char>((k + static_cast<unsigned char>(i * 31)) & 0xFF);
        output[i] = static_cast<char>(static_cast<unsigned char>(data[i]) ^ k);
    }
    return output;
}