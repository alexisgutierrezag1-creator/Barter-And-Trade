# Barter & Trade

A modular **C++17** peer-to-peer marketplace engine supporting fixed-price sales, multi-party item bartering, thread-safe escrow state management, input validation, cryptographic hashing/encryption, encrypted file persistence, and empirical algorithmic benchmarking[cite: 2].

## Project Structure

```text
Barter And Trade/
├── include/
│   ├── AVLTree.hpp
│   ├── BarterGraph.hpp
│   ├── Benchmark.hpp
│   ├── Escrow.hpp
│   ├── HashTable.hpp
│   ├── Listing.hpp
│   ├── SearchSort.hpp
│   ├── Security.hpp
│   ├── Storage.hpp
│   ├── User.hpp
│   └── Validator.hpp
├── src/
│   ├── BarterGraph.cpp
│   ├── Benchmark.cpp
│   ├── Escrow.cpp
│   ├── Listing.cpp
│   ├── SearchSort.cpp
│   ├── Security.cpp
│   ├── Storage.cpp
│   ├── User.cpp
│   └── Validator.cpp
├── main.cpp
└── README.md