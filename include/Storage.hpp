/*
 * File: include/Storage.hpp
 * Responsibility: Hex-encoded encrypted user persistence and listing snapshot save/load
 * Complexity: O(n * m) file serialization/deserialization
 */
#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <string>
#include <vector>
#include <memory>
#include "User.hpp"
#include "Listing.hpp"

class Storage {
private:
    static std::string toHex(const std::string& raw);
    static std::string fromHex(const std::string& hex);

public:
    // Encrypts user records at rest and writes them to filepath
    static void saveUsersEncrypted(
        const std::string& filepath,
        const std::vector<User>& users,
        const std::string& cipherKey
    );

    // Reads encrypted user records from filepath and decrypts them
    static std::vector<User> loadUsersEncrypted(
        const std::string& filepath,
        const std::string& cipherKey
    );

    // Saves polymorphic listings (SALE and BARTER) to a structured file
    static void saveListings(
        const std::string& filepath,
        const std::vector<const Listing*>& listings
    );
    
    // Loads listings back from a saved snapshot file
    static std::vector<std::unique_ptr<Listing>> loadListings(
        const std::string& filepath
    );
};

#endif