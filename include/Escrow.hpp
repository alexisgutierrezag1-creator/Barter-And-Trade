/*
 * File: include/Escrow.hpp
 * Responsibility: Thread-safe escrow state machine for Barter & Trade transactions.
 * Complexity: O(1) average per state transition/lookup; O(1) lock contention scope.
 */
#ifndef ESCROW_HPP
#define ESCROW_HPP

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <mutex>

enum class EscrowState {
    FUNDS_HELD,
    SHIPPED,
    DELIVERED,
    FUNDS_RELEASED,
    DISPUTED
};

struct EscrowRecord {
    std::string escrowId;
    std::string listingId;
    std::string buyerId;
    std::string sellerId;
    double amount;
    std::string currency;
    std::string trackingNumber;
    std::string receiptHash;
    EscrowState state;
};

class EscrowManager {
private:
    std::unordered_map<std::string, EscrowRecord> records;
    std::unordered_set<std::string> lockedListings;
    mutable std::mutex escrowMutex;

    static std::string stateToString(EscrowState state);

public:
    // Thread-safe escrow creation: throws std::runtime_error if listing is already locked or buyer == seller
    std::string createEscrow(
        const std::string& escrowId,
        const std::string& listingId,
        const std::string& buyerId,
        const std::string& sellerId,
        double amount,
        const std::string& currency
    );

    // Validates tracking number via Validator and advances state to SHIPPED
    void markShipped(const std::string& escrowId, const std::string& trackingNumber);

    // Advances SHIPPED -> DELIVERED
    void confirmDelivery(const std::string& escrowId);

    // Releases funds from DELIVERED -> FUNDS_RELEASED and unlocks the listing
    double releaseFunds(const std::string& escrowId);

    // Flags an active/in-flight escrow as DISPUTED
    void openDispute(const std::string& escrowId);

    // Resolves a DISPUTED escrow by releasing funds to seller and unlocking listing
    double resolveDisputeRelease(const std::string& escrowId);

    // Resolves a DISPUTED escrow by refunding buyer and unlocking listing
    double resolveDisputeRefund(const std::string& escrowId);

    void displayEscrow(const std::string& escrowId) const;
};

#endif