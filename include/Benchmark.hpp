#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP

#include <vector>
#include <cstddef>

class Benchmark {
public:
    static void runScalingSuite(const std::vector<size_t>& sizes = {100, 10000, 100000});
};

#endif