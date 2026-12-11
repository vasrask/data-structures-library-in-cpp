#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <cstddef>
#include <functional>
#include <fstream>
#include <list>
#include <stdexcept>
#include <string>
#include <vector>

template <typename Key = int, typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class HashTable {
private:
    std::size_t capacity;
    std::vector<std::list<Key>> table;
    Hash hash;
    KeyEqual equal;

    std::size_t hashFunction(const Key& key) const {
        return hash(key) % capacity;
    }

public:
    explicit HashTable(int size)
        : capacity(size > 0 ? static_cast<std::size_t>(size) : 0), table(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("Hash table size must be positive");
        }
    }

    void insert(const Key& key) {
        table[hashFunction(key)].push_back(key);
    }

    void buildTable(const Key* elements, int count) {
        if (count < 0) {
            throw std::invalid_argument("Hash table build size cannot be negative");
        }
        for (auto& bucket : table) {
            bucket.clear();
        }
        for (int i = 0; i < count; ++i) {
            insert(elements[i]);
        }
    }

    void printTable(std::ofstream& output) const {
        for (std::size_t i = 0; i < capacity; ++i) {
            if (!table[i].empty()) {
                output << "Index " << i << ":";
                for (const auto& element : table[i]) {
                    output << " " << element;
                }
                output << std::endl;
            }
        }
    }

    int getSize() const {
        int count = 0;
        for (const auto& bucket : table) {
            count += static_cast<int>(bucket.size());
        }
        return count;
    }

    std::string search(const Key& key) const {
        const auto& bucket = table[hashFunction(key)];
        for (const auto& element : bucket) {
            if (equal(element, key)) {
                return "SUCCESS";
            }
        }
        return "FAILURE";
    }
};

#endif // HASHTABLE_H
