#include "trie.h"
namespace clinic {
Trie::Trie() : root_(std::make_unique<Node>()) {}
void Trie::insert(const std::string&) { /* TODO(Đăng) */ }
bool Trie::search(const std::string&) const { /* TODO(Đăng) */ return false; }
bool Trie::startsWith(const std::string&) const { /* TODO(Đăng) */ return false; }
std::vector<std::string> Trie::autocomplete(const std::string&,std::size_t) const { /* TODO(Đăng) */ return {}; }
}
