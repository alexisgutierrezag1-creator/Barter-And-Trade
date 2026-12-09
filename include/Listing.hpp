/*
 * File: include/Listing.hpp
 * Responsibility: Base Listing with SaleListing and BarterListing subclasses
 * Complexity: O(1) field access and polymorphic display.
 */
#ifndef LISTING_HPP
#define LISTING_HPP

#include <string>
#include <memory>

enum class ListingType { SALE, BARTER, HYBRID };

class Listing {
protected:
    std::string listingId;
    std::string ownerId;
    std::string title;
    std::string description;
    double valuation;  // used for AVL Tree sorting/indexing
    bool isActive;

public:
    Listing(std::string id, std::string owner, std::string t, std::string desc, double val);
    virtual ~Listing() = default;

    virtual ListingType getType() const = 0;  // Pure virtual method for polymorphism

    std::string getListingId() const;
    double getValuation() const;
    bool getIsActive() const;
    void closeListing();

    virtual void displayDetails() const = 0;
};

// Derived Class: Pure Sale Listing
class SaleListing : public Listing {
private:
    std::string acceptedCurrency;  // e.g., USD, BTC, Peso

public:
    SaleListing(std::string id, std::string owner, std::string t, std::string desc, double val, std::string currency);
    ListingType getType() const override;
    void displayDetails() const override;
};

// Derived Class: Pure Barter Listing
class BarterListing : public Listing {
private :
    std::string desiredItemDescription;  // What the owner wants in exchange

public:
    BarterListing(std::string id, std::string owner, std::string t, std::string desc, double val, std::string desired);
    ListingType getType() const override;
    void displayDetails() const override;
};

// Derived Class: Hybrid Listing (Sale + Barter)
class HybridListing : public Listing {
private:
    std::string acceptedCurrency;
    std::string desiredItemDescription;

public:
    HybridListing(
        std::string id,
        std::string owner,
        std::string t,
        std::string desc,
        double val,
        std::string currency,
        std::string desired
    );
    ListingType getType() const override;
    void displayDetails() const override;
};

#endif