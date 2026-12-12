#include "hash_table.h"
namespace clinic {
HashTable::HashTable() : table_(16) {}
bool HashTable::insert(const std::string&, const Patient&) { /* TODO(Nhật) */ return false; }
Patient* HashTable::find(const std::string&) { /* TODO(Nhật) */ return nullptr; }
const Patient* HashTable::find(const std::string&) const { /* TODO(Nhật) */ return nullptr; }
bool HashTable::remove(const std::string&) { /* TODO(Nhật) */ return false; }
bool HashTable::contains(const std::string& key) const { return find(key)!=nullptr; }
std::size_t HashTable::size() const { return size_; }
std::size_t HashTable::hashKey(const std::string&) const { /* TODO(Nhật) */ return 0; }
void HashTable::rehash() { /* TODO(Nhật) */ }
}
