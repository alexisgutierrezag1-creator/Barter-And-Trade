/*
 * File: include/SearchSort.hpp
 * Responsibility: Merge Sort and Binary Search over item valuations
 * Complexity: Merge Sort O(n \log n) time / O(n) auxiliary space; Binary Search O(\log n) time / O(1) space
 */
#ifndef SEARCHSORT_HPP
#define SEARCHSORT_HPP

#include <vector>
#include "Listing.hpp"

class SearchSort {
public:
    // Sorts a vector of Listing* by valuation ascending using Merge Sort: O(n log n)
    static void mergeSortByValuation(std::vector<Listing*>& items);

    // Binary search on a valuation-sorted vector; returns index or -1 if not found: O(log n)
    static int binarySearchByValuation(const std::vector<Listing*>& sortedItems, double targetValuation);

private:
    static void mergeSortHelper(std::vector<Listing*>& items, int left, int right);
    static void merge(std::vector<Listing*>& items, int left, int mid, int right);
};

#endif