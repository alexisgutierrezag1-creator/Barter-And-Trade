/*
 * File: src/SearchSort.cpp
 * Responsibility: Merge Sort and Binary Search over item valuations
 * Complexity: Merge Sort O(n \log n) time / O(n) auxiliary space; Binary Search O(\log n) time / O(1) space
 */
#include "../include/SearchSort.hpp"

void SearchSort::mergeSortByValuation(std::vector<Listing*>& items) {
    if (items.size() <= 1) {
        return;
    }
    mergeSortHelper(items, 0, static_cast<int>(items.size()) - 1);
}

void SearchSort::mergeSortHelper(std::vector<Listing*>& items, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortHelper(items, left, mid);
    mergeSortHelper(items, mid + 1, right);
    merge(items, left, mid, right);
}

void SearchSort::merge(std::vector<Listing*>& items, int left, int mid, int right) {
    std::vector<Listing*> leftVec(items.begin() + left, items.begin() + mid + 1);
    std::vector<Listing*> rightVec(items.begin() + mid + 1, items.begin() + right + 1);

    size_t i = 0, j = 0;
    int k = left;

    while (i < leftVec.size() && j < rightVec.size()) {
        if (leftVec[i]->getValuation() <= rightVec[j]->getValuation()) {
            items[k++] = leftVec[i++];
        } else {
            items[k++] = rightVec[j++];
        }
    }

    while (i < leftVec.size()) {
        items[k++] = leftVec[i++];
    }

    while (j < rightVec.size()) {
        items[k++] = rightVec[j++];
    }
}

int SearchSort::binarySearchByValuation(const std::vector<Listing*>& sortedItems, double targetValuation) {
    int low = 0;
    int high = static_cast<int>(sortedItems.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        double currentVal = sortedItems[mid]->getValuation();

        if (currentVal == targetValuation) {
            return mid;
        } else if (currentVal < targetValuation) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}