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
        
        // Perfect forwarding constructor to support both copyable and move-only types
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
        buckets.resize(capacity);
    }

    // Insert or update using forwarding references (supports std::move for unique_ptr)
    template <typename T>
    void insert(const K& key, T&& value) {
        size_t index = getBucketIndex(key);
        for (auto& node : buckets[index]) {
            if (node.key == key) {
                node.value = std::forward<T>(value); // Update existing safely
                return;
            }
        }
        buckets[index].emplace_back(key, std::forward<T>(value));
        size++;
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
};

#endif