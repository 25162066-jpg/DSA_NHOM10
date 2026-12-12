#pragma once
#include "models.h"
#include <cstddef>
#include <string>
#include <vector>
namespace clinic {
// Nhật: tự cài Hash Table, không thay bằng std::unordered_map.
class HashTable {
public:
    HashTable();
    bool insert(const std::string& key, const Patient& value);
    Patient* find(const std::string& key);
    const Patient* find(const std::string& key) const;
    bool remove(const std::string& key);
    bool contains(const std::string& key) const;
    std::size_t size() const;
private:
    struct Entry { std::string key; Patient value; bool occupied=false; bool deleted=false; };
    std::vector<Entry> table_;
    std::size_t size_=0;
    std::size_t hashKey(const std::string& key) const;
    void rehash();
};
}
