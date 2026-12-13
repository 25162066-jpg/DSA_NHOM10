#include "core/trie.h"

#include <cassert>
#include <string>

int main() {
    clinic::Trie trie;

    trie.insert("Paracetamol");
    trie.insert("Paracetamol + Codein");

    assert(trie.search("PARACETAMOL"));
    assert(trie.startsWith("Para"));
    assert(!trie.startsWith("acetamol")); // Chỉ khớp từ đầu chuỗi.

    const auto medicines = trie.autocomplete("para", 10);
    assert(medicines.size() == 2);

    clinic::Patient patient{"BN001", u8"Nguyễn Văn An", "BH001"};
    trie.insert(patient);

    assert(trie.search("NGUYEN VAN AN"));
    const auto patientIds = trie.searchPrefix("nguyen");
    assert(patientIds.size() == 1);
    assert(patientIds.front() == "BN001");

    assert(trie.remove(patient));
    assert(trie.searchPrefix("nguyen").empty());

    for (int i = 0; i < 15; ++i) {
        trie.insert("A Medicine " + std::to_string(i));
    }
    const auto limited = trie.autocomplete("a", 100);
    assert(limited.size() == 10);

    assert(trie.remove("Paracetamol"));
    assert(!trie.search("Paracetamol"));
    assert(trie.search("Paracetamol + Codein"));
}