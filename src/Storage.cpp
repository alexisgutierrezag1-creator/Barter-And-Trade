/*
 * File: src/Storage.cpp
 * Responsibility: Hex-encoded encrypted user persistence and listing snapshot save/load
 * Complexity: O(n * m) file serialization/deserialization
 */
#include "../include/Storage.hpp"
#include "../include/Security.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

std::string Storage::toHex(const std::string& raw) {
    std::ostringstream oss;
    for (unsigned char c : raw) {
        oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(c);
    }
    return oss.str();
}

std::string Storage::fromHex(const std::string& hex) {
    if (hex.size() % 2 != 0) {
        throw std::runtime_error("Corrupted hex payload in storage file.");
    }
    std::string raw;
    raw.reserve(hex.size() / 2);
    for (size_t i = 0; i < hex.size(); i += 2) {
        unsigned int byteVal = 0;
        std::istringstream iss(hex.substr(i, 2));
        if (!(iss >> std::hex >> byteVal)) {
            throw std::runtime_error("Invalid hex character in storage file.");
        }
        raw.push_back(static_cast<char>(byteVal));
    }
    return raw;
}

void Storage::saveUsersEncrypted(
    const std::string& filepath,
    const std::vector<User>& users,
    const std::string& cipherKey
) {
    std::ofstream outFile(filepath);
    if (!outFile.is_open()) {
        throw std::runtime_error("Failed to open file for writing: " + filepath);
    }

    for (const auto& u : users) {
        // Format: userId|username|balance
        std::ostringstream plain;
        plain << u.getUserId() << "|" << u.getUsername() << "|" << u.getWalletBalance();
        std::string encrypted = Security::xorCipher(plain.str(), cipherKey);
        outFile << toHex(encrypted) << "\n";
    }
}

std::vector<User> Storage::loadUsersEncrypted(
    const std::string& filepath,
    const std::string& cipherKey
) {
    std::ifstream inFile(filepath);
    if (!inFile.is_open()) {
        throw std::runtime_error("Failed to open file for reading: " + filepath);
    }

    std::vector<User> loadedUsers;
    std::string hexLine;

    while (std::getline(inFile, hexLine)) {
        if (hexLine.empty()) {
            continue;
        }
        std::string encrypted = fromHex(hexLine);
        std::string plain = Security::xorCipher(encrypted, cipherKey);

        std::istringstream ss(plain);
        std::string id, uname, balStr;
        if (!std::getline(ss, id, '|') ||
            !std::getline(ss, uname, '|') ||
            !std::getline(ss, balStr, '|')) {
            throw std::runtime_error("Malformed decrypted user record.");
        }

        double balance = std::stod(balStr);
        loadedUsers.emplace_back(id, uname, "RESTORED_HASH", balance);
    }

    return loadedUsers;
}

void Storage::saveListings(
    const std::string& filepath,
    const std::vector<const Listing*>& listings
) {
    std::ofstream outFile(filepath);
    if (!outFile.is_open()) {
        throw std::runtime_error("Failed to open listings file: " + filepath);
    }

    for (const Listing* item : listings) {
        if (!item) continue;
        std::string typeTag = (item->getType() == ListingType::SALE) ? "SALE" : "BARTER";
        outFile << typeTag << "|"
                << item->getListingId() << "|"
                << item->getValuation() << "|"
                << (item->getIsActive() ? "ACTIVE" : "CLOSED") << "\n";
    }
}

std::vector<std::unique_ptr<Listing>> Storage::loadListings(const std::string& filepath) {
    std::ifstream inFile(filepath);
    if (!inFile.is_open()) {
        throw std::runtime_error("Failed to open listings file for reading: " + filepath);
    }

    std::vector<std::unique_ptr<Listing>> loaded;
    std::string line;

    while (std::getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream ss(line);
        std::string typeTag, id, valStr, statusStr;
        if (!std::getline(ss, typeTag, '|') ||
            !std::getline(ss, id, '|') ||
            !std::getline(ss, valStr, '|') ||
            !std::getline(ss, statusStr, '|')) {
            throw std::runtime_error("Malformed listing record in snapshot.");
        }

        double val = std::stod(valStr);
        std::unique_ptr<Listing> item;
        if (typeTag == "BARTER") {
            item = std::make_unique<BarterListing>(
                id, "RESTORED", id, "Restored barter listing", val, "Open to offers"
            );
        } else {
            item = std::make_unique<SaleListing>(
                id, "RESTORED", id, "Restored sale listing", val, "USD"
            );
        }

        if (statusStr == "CLOSED") {
            item->closeListing();
        }
        loaded.push_back(std::move(item));
    }

    return loaded;
}