/*
 * File: main.cpp
 * Responsibility: Integration test and CLI demonstration driver for Barter & Trade.
 * Complexity: Orchestrates O(1) hash lookups, O(n log n) Merge Sort, O(log n) Binary Search, and DFS cycle detection.
 */
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <stdexcept>
#include "include/User.hpp"
#include "include/Listing.hpp"
#include "include/HashTable.hpp"
#include "include/Validator.hpp"
#include "include/BarterGraph.hpp"
#include "include/SearchSort.hpp"
#include "include/Security.hpp"
#include "include/Escrow.hpp"
#include "include/Storage.hpp"
#include "include/Benchmark.hpp"

int main() {
    std::cout << "=== Barter & Trade: Phase 2, 3 & 4 Test ===" << std::endl;

    // 1. Regex Validation Checks
    std::cout << "\n--- Regex Validation ---" << std::endl;
    std::cout << "Currency 'USD' valid? " << (Validator::isValidCurrencyCode("USD") ? "Yes" : "No") << "\n";
    std::cout << "Currency 'usd1' valid? " << (Validator::isValidCurrencyCode("usd1") ? "Yes" : "No") << "\n";
    std::cout << "Tracking '1Z999AA10123456784' valid? "
              << (Validator::isValidTrackingNumber("1Z999AA10123456784") ? "Yes" : "No") << "\n";
    std::cout << "Tracking 'bad!' valid? "
              << (Validator::isValidTrackingNumber("bad!") ? "Yes" : "No") << "\n";

    // 2. Populate HashTables
    HashTable<std::string, User> userTable;
    HashTable<std::string, std::unique_ptr<Listing>> listingTable;

    std::string aliceHash = Security::hashWithSalt("AlicePass123", "salt_U001");
    userTable.insert("U001", User("U001", "Alice123", aliceHash, 150.00));
    userTable.insert("U002", User("U002", "BobTrades", "hash_bob", 200.00));
    userTable.insert("U003", User("U003", "CaraSwap", "hash_cara", 90.00));

    listingTable.insert("L001", std::make_unique<SaleListing>(
        "L001", "U001", "Mechanical Keyboard", "Cherry MX Blue switches.", 75.00, "USD"
    ));
    listingTable.insert("L002", std::make_unique<BarterListing>(
        "L002", "U001", "Electric Guitar", "Fender Stratocaster.", 350.00, "Graphics card or synth"
    ));
    listingTable.insert("L003", std::make_unique<BarterListing>(
        "L003", "U002", "RTX Graphics Card", "Used GPU in great shape.", 340.00, "Audio interface or pedals"
    ));
    listingTable.insert("L004", std::make_unique<SaleListing>(
        "L004", "U003", "Studio Microphone", "Condenser mic with boom arm.", 120.00, "USD"
    ));

    // 3. Merge Sort & Binary Search by Valuation (with bounds check)
    std::vector<Listing*> sortableListings;
    std::string ids[] = {"L001", "L002", "L003", "L004"};
    for (const auto& id : ids) {
        auto* ptr = listingTable.search(id);
        if (ptr && *ptr) {
            sortableListings.push_back(ptr->get());
        }
    }

    SearchSort::mergeSortByValuation(sortableListings);

    std::cout << "\n--- Listings Sorted by Valuation (Merge Sort) ---" << std::endl;
    for (const Listing* item : sortableListings) {
        std::cout << "$" << item->getValuation() << " - " << item->getListingId() << "\n";
    }

    double targetPrice = 120.00;
    int foundIdx = SearchSort::binarySearchByValuation(sortableListings, targetPrice);
    if (foundIdx != -1) {
        std::cout << "Binary search for $" << targetPrice << " -> index: " << foundIdx
                  << " (" << sortableListings[foundIdx]->getListingId() << ")\n";
    } else {
        std::cout << "Binary search for $" << targetPrice << " -> not found.\n";
    }

    // 4. Barter Graph & DFS Trade Cycle Detection
    BarterGraph barterGraph;
    barterGraph.addTradeWant("U001", "U002"); // Alice wants Bob's item
    barterGraph.addTradeWant("U002", "U003"); // Bob wants Cara's item
    barterGraph.addTradeWant("U003", "U001"); // Cara wants Alice's item

    barterGraph.displayGraph();

    auto cycles = barterGraph.findCyclesForUser("U001");
    std::cout << "\n--- Trade Cycles Found for U001 ---" << std::endl;
    for (const auto& cycle : cycles) {
        for (size_t i = 0; i < cycle.size(); ++i) {
            std::cout << cycle[i];
            if (i + 1 < cycle.size()) {
                std::cout << " -> ";
            }
        }
        std::cout << "\n";
    }

    // 5. Security: Salted Password Check & Symmetric Cipher
    std::cout << "\n--- Security: Salted Hash & Cipher ---" << std::endl;
    User* alicePtr = userTable.search("U001");
    if (alicePtr) {
        bool validLogin = alicePtr->verifyPassword(Security::hashWithSalt("AlicePass123", "salt_U001"));
        std::cout << "Alice password verified? " << (validLogin ? "Yes" : "No") << "\n";
    }

    std::string address = "450 Pine St, Longview, TX";
    std::string cipherKey = "BarterSecretKey";
    std::string cipherText = Security::xorCipher(address, cipherKey);
    std::string plainText = Security::xorCipher(cipherText, cipherKey);
    std::cout << "Decrypted address matches? " << (plainText == address ? "Yes" : "No") << "\n";

    // 6. Concurrency: Two Buyers Racing on Listing L001
    std::cout << "\n--- Concurrency: Escrow Lock Race on L001 ---" << std::endl;
    EscrowManager escrowMgr;
    std::mutex logMutex;
    std::string winningEscrowId;

    auto tryLockListing = [&](const std::string& escrowId, const std::string& buyerId) {
        try {
            escrowMgr.createEscrow(escrowId, "L001", buyerId, "U001", 75.00, "USD");
            std::lock_guard<std::mutex> lock(logMutex);
            winningEscrowId = escrowId;
            std::cout << buyerId << " locked L001 into escrow " << escrowId << ".\n";
        } catch (const std::exception& ex) {
            std::lock_guard<std::mutex> lock(logMutex);
            std::cout << buyerId << " rejected: " << ex.what() << "\n";
        }
    };

    std::thread buyerThread1(tryLockListing, "E001", "U002");
    std::thread buyerThread2(tryLockListing, "E002", "U003");
    buyerThread1.join();
    buyerThread2.join();

    // 7. Escrow State Machine Flow & Dispute Resolution
    std::cout << "\n--- Escrow State Machine Progression ---" << std::endl;
    try {
        escrowMgr.markShipped(winningEscrowId, "1Z999AA10123456784");
        escrowMgr.confirmDelivery(winningEscrowId);
        double payout = escrowMgr.releaseFunds(winningEscrowId);
        std::cout << "Released $" << payout << " for " << winningEscrowId << ".\n";
        escrowMgr.displayEscrow(winningEscrowId);

        // Dispute & refund path on a second escrow
        escrowMgr.createEscrow("E003", "L004", "U002", "U003", 120.00, "USD");
        escrowMgr.openDispute("E003");
        double refunded = escrowMgr.resolveDisputeRefund("E003");
        std::cout << "Dispute on E003 resolved with $" << refunded << " refund to buyer U002.\n";
    } catch (const std::exception& ex) {
        std::cout << "Escrow error: " << ex.what() << "\n";
    }

    // 8. Encrypted File Persistence
    std::cout << "\n--- Persistence: Encrypted Save & Load ---" << std::endl;
    try {
        std::vector<User> usersToSave = {
            User("U001", "Alice123", aliceHash, 150.00),
            User("U002", "BobTrades", "hash_bob", 200.00),
            User("U003", "CaraSwap", "hash_cara", 90.00)
        };
        Storage::saveUsersEncrypted("users_encrypted.dat", usersToSave, cipherKey);

        std::vector<User> restoredUsers = Storage::loadUsersEncrypted("users_encrypted.dat", cipherKey);
        std::cout << "Restored " << restoredUsers.size() << " users from encrypted disk storage:\n";
        for (const auto& u : restoredUsers) {
            std::cout << "  " << u.getUserId() << " | " << u.getUsername()
                      << " | $" << u.getWalletBalance() << "\n";
        }

        std::vector<const Listing*> constListings(sortableListings.begin(), sortableListings.end());
        Storage::saveListings("listings_snapshot.dat", constListings);
        auto loadedListings = Storage::loadListings("listings_snapshot.dat");
        std::cout << "Saved and reloaded " << loadedListings.size() << " listings from listings_snapshot.dat.\n";
    } catch (const std::exception& ex) {
        std::cout << "Storage error: " << ex.what() << "\n";
    }

    // 9. Empirical Performance Benchmark (N = 100; 10,000; 100,000)
    Benchmark::runScalingSuite({100, 10000, 100000});

    return 0;
}