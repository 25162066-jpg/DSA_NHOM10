#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "models.h"

namespace clinic {
class HashTable {
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(const std::string& key, const Patient& patient);

    Patient* find(const std::string& key);
    const Patient* find(const std::string& key) const;

    bool remove(const std::string& key);

    bool contains(const std::string& key) const;

    size_t size() const;

    bool empty() const;

private:
    struct Node {
        std::string key;
        Patient patient;
        Node* next;
    };

    std::vector<Node*> buckets;
    size_t itemCount;

    size_t getIndex(const std::string& key, size_t numBuckets) const;

    Node* findNode(const std::string& key) const;

    void rehash();
};
}