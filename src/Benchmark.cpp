/*
 * File: include/Benchmark.hpp
 * Responsibility: Scaling timing harness for N = 100, 10,000, and 100,000
 * Complexity: benchmarks O(1) hash lookup, O(n) scan, O(n \log n) sort, and O(\log n) search
*/
#include "../include/Benchmark.hpp"
#include "../include/Listing.hpp"
#include "../include/HashTable.hpp"
#include "../include/SearchSort.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <memory>
#include <random>
#include <string>

void Benchmark::runScalingSuite(const std::vector<size_t>& sizes) {
    std::cout << "\n=== Empirical Algorithmic Benchmark ===" << std::endl;
    std::cout << std::left
              << std::setw(12) << "Items (N)"
              << std::setw(18) << "Hash Lookup (us)"
              << std::setw(18) << "Linear Scan (us)"
              << std::setw(18) << "Merge Sort (us)"
              << std::setw(18) << "Bin Search (us)" << "\n";
    std::cout << std::string(84, '-') << "\n";

    std::mt19937 rng(42);
    std::uniform_real_distribution<double> priceDist(5.0, 5000.0);

    for (size_t n : sizes) {
        HashTable<std::string, std::unique_ptr<Listing>> table(n * 2 + 1);
        std::vector<Listing*> ptrList;
        ptrList.reserve(n);

        for (size_t i = 0; i < n; ++i) {
            std::string id = "L" + std::to_string(100000 + i);
            double price = priceDist(rng);
            auto item = std::make_unique<SaleListing>(id, "U001", "BenchItem", "Desc", price, "USD");
            ptrList.push_back(item.get());
            table.insert(id, std::move(item));
        }

        std::string targetId = "L" + std::to_string(100000 + (n - 1));
        double targetPrice = ptrList[n / 2]->getValuation();

        // 1. HashTable O(1) lookup (averaged over 1,000 queries)
        auto t0 = std::chrono::high_resolution_clock::now();
        for (int q = 0; q < 1000; ++q) {
            volatile auto* res = table.search(targetId);
            (void)res;
        }
        auto t1 = std::chrono::high_resolution_clock::now();
        double hashUs = std::chrono::duration<double, std::micro>(t1 - t0).count() / 1000.0;

        // 2. Linear scan O(n) lookup (averaged over 100 queries)
        auto t2 = std::chrono::high_resolution_clock::now();
        for (int q = 0; q < 100; ++q) {
            for (const Listing* item : ptrList) {
                if (item->getListingId() == targetId) {
                    break;
                }
            }
        }
        auto t3 = std::chrono::high_resolution_clock::now();
        double linearUs = std::chrono::duration<double, std::micro>(t3 - t2).count() / 100.0;

        // 3. Merge Sort O(n log n)
        auto t4 = std::chrono::high_resolution_clock::now();
        SearchSort::mergeSortByValuation(ptrList);
        auto t5 = std::chrono::high_resolution_clock::now();
        double sortUs = std::chrono::duration<double, std::micro>(t5 - t4).count();

        // 4. Binary Search O(log n) (averaged over 1,000 queries)
        auto t6 = std::chrono::high_resolution_clock::now();
        for (int q = 0; q < 1000; ++q) {
            volatile int idx = SearchSort::binarySearchByValuation(ptrList, targetPrice);
            (void)idx;
        }
        auto t7 = std::chrono::high_resolution_clock::now();
        double binUs = std::chrono::duration<double, std::micro>(t7 - t6).count() / 1000.0;

        std::cout << std::left << std::fixed << std::setprecision(2)
                  << std::setw(12) << n
                  << std::setw(18) << hashUs
                  << std::setw(18) << linearUs
                  << std::setw(18) << sortUs
                  << std::setw(18) << binUs << "\n";
    }
}