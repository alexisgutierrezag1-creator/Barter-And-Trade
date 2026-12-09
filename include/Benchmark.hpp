/*
 * File: include/Benchmark.hpp
 * Responsibility: Scaling timing harness for N = 100, 10,000, and 100,000
 * Complexity: benchmarks O(1) hash lookup, O(n) scan, O(n \log n) sort, and O(\log n) search
*/
 #ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <vector>
#include <cstddef>

class Benchmark {
public:
    static void runScalingSuite(const std::vector<size_t>& sizes = {100, 10000, 100000});
};

#endif