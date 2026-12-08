#include <iostream>
#include <memory>
#include <vector>
#include "include/User.hpp"
#include "include/Listing.hpp"
#include "include/HashTable.hpp"
#include "include/Validator.hpp"
#include "include/BarterGraph.hpp"
#include "include/SearchSort.hpp"

int main() {
    std::cout << "=== Barter & Trade: Phase 2 Test ===" << std::endl;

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

    userTable.insert("U001", User("U001", "Alice123", "hash_alice", 150.00));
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

    // 3. Merge Sort & Binary Search by Valuation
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
    std::cout << "Binary search for $" << targetPrice << " -> index: " << foundIdx << "\n";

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

    return 0;
}