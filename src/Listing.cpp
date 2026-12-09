/*
 * File: src/Listing.cpp
 * Responsibility: Base Listing with SaleListing and BarterListing subclasses
 * Complexity: O(1) field access and polymorphic display.
 */
#include "../include/Listing.hpp"
#include <iostream>

// Base Listing Implementation
Listing::Listing(std::string id, std::string owner, std::string t, std::string desc, double val)
    : listingId(id), ownerId(owner), title(t), description(desc), valuation(val), isActive(true) {}

std::string Listing::getListingId() const {
    return listingId;
}

double Listing::getValuation() const {
    return valuation;
}

bool Listing::getIsActive() const {
    return isActive;
}

void Listing::closeListing() {
    isActive = false;
}

// Sale Listing Implementation
SaleListing::SaleListing(std::string id, std::string owner, std::string t, std::string desc, double val, std::string currency)
    : Listing(id, owner, t, desc, val), acceptedCurrency(currency) {}

ListingType SaleListing::getType() const {
    return ListingType::SALE;
}

void SaleListing::displayDetails() const {
    std::cout << "[SALE] " << title << " - $" << valuation << " " << acceptedCurrency << "\n"
              << "Description: " << description << "\n"
              << "Seller ID: " << ownerId << "\n";
}

// Barter Listing Implementation
BarterListing::BarterListing(std::string id, std::string owner, std::string t, std::string desc, double val, std::string desired)
    : Listing(id, owner, t, desc, val), desiredItemDescription(desired) {}

ListingType BarterListing::getType() const {
    return ListingType::BARTER;
}

void BarterListing::displayDetails() const {
    std::cout << "[BARTER] " << title << " (Estimated Value: $" << valuation << ")\n"
              << "Description: " << description << "\n"
              << "Looking For: " << desiredItemDescription << "\n"
              << "Owner ID: " << ownerId << "\n";
}

// Hybrid Listing Implementation
HybridListing::HybridListing(
    std::string id,
    std::string owner,
    std::string t,
    std::string desc,
    double val,
    std::string currency,
    std::string desired
) : Listing(id, owner, t, desc, val),
    acceptedCurrency(currency),
    desiredItemDescription(desired) {}

ListingType HybridListing::getType() const {
    return ListingType::HYBRID;
}

void HybridListing::displayDetails() const {
    std::cout << "[HYBRID] " << title << " - $" << valuation << " " << acceptedCurrency << "\n"
              << "Description: " << description << "\n"
              << "Also Open to Barter For: " << desiredItemDescription << "\n"
              << "Owner ID: " << ownerId << "\n";
}