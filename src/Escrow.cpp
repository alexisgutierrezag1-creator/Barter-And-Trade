/*
 * File: src/Escrow.cpp
 * Responsibility: Implements EscrowManager transitions, dispute resolution, and mutex guards.
 * Complexity: O(1) average hash map/set operations; space O(E + L) for escrows and locks.
 */
#include "../include/Escrow.hpp"
#include "../include/Validator.hpp"
#include "../include/Security.hpp"
#include <iostream>
#include <stdexcept>

std::string EscrowManager::stateToString(EscrowState state) {
    switch (state) {
        case EscrowState::FUNDS_HELD:     return "FUNDS_HELD";
        case EscrowState::SHIPPED:        return "SHIPPED";
        case EscrowState::DELIVERED:      return "DELIVERED";
        case EscrowState::FUNDS_RELEASED: return "FUNDS_RELEASED";
        case EscrowState::DISPUTED:       return "DISPUTED";
        default:                          return "UNKNOWN";
    }
}

std::string EscrowManager::createEscrow(
    const std::string& escrowId,
    const std::string& listingId,
    const std::string& buyerId,
    const std::string& sellerId,
    double amount,
    const std::string& currency
) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    if (amount <= 0.0) {
        throw std::invalid_argument("Escrow amount must be greater than zero.");
    }
    if (buyerId == sellerId) {
        throw std::runtime_error("Buyer and seller cannot be the same user.");
    }
    if (!Validator::isValidCurrencyCode(currency)) {
        throw std::invalid_argument("Invalid currency code for escrow.");
    }
    if (lockedListings.find(listingId) != lockedListings.end()) {
        throw std::runtime_error("Listing " + listingId + " is already locked in an active escrow.");
    }
    if (records.find(escrowId) != records.end()) {
        throw std::runtime_error("Escrow ID " + escrowId + " already exists.");
    }

    std::string payload = escrowId + "|" + listingId + "|" + buyerId + "|" + sellerId + "|" + std::to_string(amount);
    std::string receipt = Security::hashWithSalt(payload, "ESCROW_SALT_2026");

    EscrowRecord rec{
        escrowId,
        listingId,
        buyerId,
        sellerId,
        amount,
        currency,
        "",
        receipt,
        EscrowState::FUNDS_HELD
    };

    records[escrowId] = rec;
    lockedListings.insert(listingId);
    return escrowId;
}

void EscrowManager::markShipped(const std::string& escrowId, const std::string& trackingNumber) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state != EscrowState::FUNDS_HELD) {
        throw std::runtime_error("Cannot mark shipped unless state is FUNDS_HELD.");
    }
    if (!Validator::isValidTrackingNumber(trackingNumber)) {
        throw std::invalid_argument("Tracking number failed regex validation: " + trackingNumber);
    }

    it->second.trackingNumber = trackingNumber;
    it->second.state = EscrowState::SHIPPED;
}

void EscrowManager::confirmDelivery(const std::string& escrowId) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state != EscrowState::SHIPPED) {
        throw std::runtime_error("Cannot confirm delivery unless state is SHIPPED.");
    }

    it->second.state = EscrowState::DELIVERED;
}

double EscrowManager::releaseFunds(const std::string& escrowId) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state != EscrowState::DELIVERED) {
        throw std::runtime_error("Funds can only be released after delivery is confirmed.");
    }

    it->second.state = EscrowState::FUNDS_RELEASED;
    lockedListings.erase(it->second.listingId);
    return it->second.amount;
}

void EscrowManager::openDispute(const std::string& escrowId) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state == EscrowState::FUNDS_RELEASED) {
        throw std::runtime_error("Cannot dispute already released funds.");
    }

    it->second.state = EscrowState::DISPUTED;
}

double EscrowManager::resolveDisputeRelease(const std::string& escrowId) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state != EscrowState::DISPUTED) {
        throw std::runtime_error("Escrow must be in DISPUTED state to resolve by release.");
    }

    it->second.state = EscrowState::FUNDS_RELEASED;
    lockedListings.erase(it->second.listingId);
    return it->second.amount;
}

double EscrowManager::resolveDisputeRefund(const std::string& escrowId) {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        throw std::runtime_error("Escrow record not found: " + escrowId);
    }
    if (it->second.state != EscrowState::DISPUTED) {
        throw std::runtime_error("Escrow must be in DISPUTED state to resolve by refund.");
    }

    it->second.state = EscrowState::FUNDS_HELD;
    lockedListings.erase(it->second.listingId);
    return it->second.amount;
}

void EscrowManager::displayEscrow(const std::string& escrowId) const {
    std::lock_guard<std::mutex> lock(escrowMutex);

    auto it = records.find(escrowId);
    if (it == records.end()) {
        std::cout << "Escrow " << escrowId << " not found.\n";
        return;
    }

    const auto& r = it->second;
    std::cout << "[" << r.escrowId << "] Listing: " << r.listingId
              << " | Buyer: " << r.buyerId << " -> Seller: " << r.sellerId
              << " | Amount: $" << r.amount << " " << r.currency
              << " | State: " << stateToString(r.state);
    if (!r.trackingNumber.empty()) {
        std::cout << " | Tracking: " << r.trackingNumber;
    }
    std::cout << " | ReceiptHash: " << r.receiptHash << "\n";
}