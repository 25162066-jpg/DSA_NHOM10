#include "hash_table.h"

namespace clinic {
const size_t INITIAL_BUCKETS = 17;

const double MAX_LOAD_FACTOR = 0.75;

HashTable::HashTable() : buckets(INITIAL_BUCKETS, nullptr), itemCount(0) {
}

HashTable::~HashTable() {
    for (size_t i = 0; i < buckets.size(); i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
}

size_t HashTable::getIndex(const std::string& key, size_t numBuckets) const {
    unsigned long long hash = 0;
    for (size_t i = 0; i < key.size(); i++) {
        hash = hash * 31 + static_cast<unsigned char>(key[i]);
    }
    return static_cast<size_t>(hash % numBuckets);
}

HashTable::Node* HashTable::findNode(const std::string& key) const {
    size_t index = getIndex(key, buckets.size());
    Node* current = buckets[index];
    while (current != nullptr) {
        if (current->key == key) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool HashTable::insert(const std::string& key, const Patient& patient) {
    if (key.empty()) {
        return false;
    }
    if (findNode(key) != nullptr) {
        return false;
    }

    double loadFactor = static_cast<double>(itemCount + 1) / buckets.size();
    if (loadFactor > MAX_LOAD_FACTOR) {
        rehash();
    }

    size_t index = getIndex(key, buckets.size());
    Node* newNode = new Node{key, patient, buckets[index]};
    buckets[index] = newNode;
    itemCount++;
    return true;
}

Patient* HashTable::find(const std::string& key) {
    Node* node = findNode(key);
    if (node == nullptr) {
        return nullptr;
    }
    return &node->patient;
}

const Patient* HashTable::find(const std::string& key) const {
    Node* node = findNode(key);
    if (node == nullptr) {
        return nullptr;
    }
    return &node->patient;
}

bool HashTable::remove(const std::string& key) {
    size_t index = getIndex(key, buckets.size());
    Node* current = buckets[index];
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            itemCount--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

bool HashTable::contains(const std::string& key) const {
    return findNode(key) != nullptr;
}

size_t HashTable::size() const {
    return itemCount;
}

bool HashTable::empty() const {
    return itemCount == 0;
}

void HashTable::rehash() {
    size_t newNumBuckets = buckets.size() * 2 + 1;
    std::vector<Node*> newBuckets(newNumBuckets, nullptr);

    for (size_t i = 0; i < buckets.size(); i++) {
        Node* current = buckets[i];
        while (current != nullptr) {
            Node* next = current->next;

            size_t newIndex = getIndex(current->key, newNumBuckets);
            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;

            current = next;
        }
    }

    buckets = newBuckets;
}
}