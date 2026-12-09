/*
 * File: include/HashTable.hpp
 * Responsibility: Separate-chaining hash map with dynamic rehashing
 * Complexity: O(1) average insert/search/delete; O(n) worst-case on collisions or rehash; space O(n)
 */
#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <utility>
#include <functional>

template <typename K, typename V>
class HashTable {
private:
    struct HashNode {
        K key;
        V value;

        template <typename T>
        HashNode(const K& k, T&& v) : key(k), value(std::forward<T>(v)) {}
    };

    std::vector<std::list<HashNode>> buckets;
    size_t capacity;
    size_t size;

    size_t getBucketIndex(const K& key) const {
        std::hash<K> hasher;
        return hasher(key) % capacity;
    }

public:
    HashTable(size_t cap = 101) : capacity(cap), size(0) {
        if (capacity < 1) capacity = 1;
        buckets.resize(capacity);
    }

    double loadFactor() const {
        return capacity == 0 ? 0.0 : static_cast<double>(size) / static_cast<double>(capacity);
    }

    void rehash(size_t newCapacity) {
        if (newCapacity < 1) newCapacity = 1;
        std::vector<std::list<HashNode>> newBuckets(newCapacity);
        std::hash<K> hasher;

        for (auto& bucket : buckets) {
            for (auto& node : bucket) {
                size_t idx = hasher(node.key) % newCapacity;
                newBuckets[idx].emplace_back(node.key, std::move(node.value));
            }
        }
        buckets = std::move(newBuckets);
        capacity = newCapacity;
    }

    // Insert or update using forwarding references (supports std::move for unique_ptr)
    template <typename T>
    void insert(const K& key, T&& value) {
        size_t index = getBucketIndex(key);
        for (auto& node : buckets[index]) {
            if (node.key == key) {
                node.value = std::forward<T>(value);
                return;
            }
        }
        buckets[index].emplace_back(key, std::forward<T>(value));
        size++;

        // Trigger dynamic resize when load factor exceeds 0.75
        if (loadFactor() > 0.75) {
            rehash(capacity * 2 + 1);
        }
    }

    // Retrieve a pointer to the value by key O(1) average time
    V* search(const K& key) {
        size_t index = getBucketIndex(key);
        for (auto& node : buckets[index]) {
            if (node.key == key) {
                return &(node.value);
            }
        }
        return nullptr;
    }

    // Remove an item by key
    bool remove(const K& key) {
        size_t index = getBucketIndex(key);
        for (auto it = buckets[index].begin(); it != buckets[index].end(); ++it) {
            if (it->key == key) {
                buckets[index].erase(it);
                size--;
                return true;
            }
        }
        return false;
    }

    size_t getSize() const {
        return size;
    }

    size_t getCapacity() const {
        return capacity;
    }
};

#endif