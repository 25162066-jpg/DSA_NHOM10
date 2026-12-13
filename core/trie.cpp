#include "trie.h"

#include <algorithm>
#include <iterator>
#include <utility>

namespace clinic {
namespace {

char32_t foldVietnamese(char32_t value) {
    if (value >= U'A' && value <= U'Z') {
        return value + (U'a' - U'A');
    }

    if (value == 0x0110 || value == 0x0111) { // Đ, đ
        return U'd';
    }

    if ((value >= 0x00C0 && value <= 0x00C5) ||
        (value >= 0x00E0 && value <= 0x00E5) ||
        value == 0x0102 || value == 0x0103 ||
        (value >= 0x1EA0 && value <= 0x1EB7)) {
        return U'a';
    }

    if ((value >= 0x00C8 && value <= 0x00CB) ||
        (value >= 0x00E8 && value <= 0x00EB) ||
        value == 0x0112 || value == 0x0113 ||
        (value >= 0x1EB8 && value <= 0x1EC7)) {
        return U'e';
    }

    if ((value >= 0x00CC && value <= 0x00CF) ||
        (value >= 0x00EC && value <= 0x00EF) ||
        value == 0x0128 || value == 0x0129 ||
        (value >= 0x1EC8 && value <= 0x1ECB)) {
        return U'i';
    }

    if ((value >= 0x00D2 && value <= 0x00D6) ||
        (value >= 0x00F2 && value <= 0x00F6) ||
        value == 0x01A0 || value == 0x01A1 ||
        (value >= 0x1ECC && value <= 0x1EE3)) {
        return U'o';
    }

    if ((value >= 0x00D9 && value <= 0x00DC) ||
        (value >= 0x00F9 && value <= 0x00FC) ||
        value == 0x0168 || value == 0x0169 ||
        value == 0x01AF || value == 0x01B0 ||
        (value >= 0x1EE4 && value <= 0x1EF1)) {
        return U'u';
    }

    if (value == 0x00DD || value == 0x00FD ||
        (value >= 0x1EF2 && value <= 0x1EF5)) {
        return U'y';
    }

    return value;
}

std::u32string decodeAndFold(const std::string& text) {
    std::u32string result;
    result.reserve(text.size());

    for (std::size_t i = 0; i < text.size();) {
        const auto first = static_cast<unsigned char>(text[i]);
        char32_t value = first;
        std::size_t length = 1;

        if ((first & 0xE0) == 0xC0 && i + 1 < text.size()) {
            const auto second = static_cast<unsigned char>(text[i + 1]);
            if ((second & 0xC0) == 0x80) {
                value = (static_cast<char32_t>(first & 0x1F) << 6) |
                        static_cast<char32_t>(second & 0x3F);
                length = 2;
            }
        } else if ((first & 0xF0) == 0xE0 && i + 2 < text.size()) {
            const auto second = static_cast<unsigned char>(text[i + 1]);
            const auto third = static_cast<unsigned char>(text[i + 2]);
            if ((second & 0xC0) == 0x80 && (third & 0xC0) == 0x80) {
                value = (static_cast<char32_t>(first & 0x0F) << 12) |
                        (static_cast<char32_t>(second & 0x3F) << 6) |
                        static_cast<char32_t>(third & 0x3F);
                length = 3;
            }
        } else if ((first & 0xF8) == 0xF0 && i + 3 < text.size()) {
            const auto second = static_cast<unsigned char>(text[i + 1]);
            const auto third = static_cast<unsigned char>(text[i + 2]);
            const auto fourth = static_cast<unsigned char>(text[i + 3]);
            if ((second & 0xC0) == 0x80 &&
                (third & 0xC0) == 0x80 &&
                (fourth & 0xC0) == 0x80) {
                value = (static_cast<char32_t>(first & 0x07) << 18) |
                        (static_cast<char32_t>(second & 0x3F) << 12) |
                        (static_cast<char32_t>(third & 0x3F) << 6) |
                        static_cast<char32_t>(fourth & 0x3F);
                length = 4;
            }
        }

        i += length;

        // Bỏ dấu tổ hợp Unicode khi tên được mã hóa theo dạng decomposed.
        if (value >= 0x0300 && value <= 0x036F) {
            continue;
        }

        result.push_back(foldVietnamese(value));
    }

    return result;
}

} // namespace

Trie::Trie() : root_(std::make_unique<Node>()) {}

std::u32string Trie::normalizeKey(const std::string& text) {
    return decodeAndFold(text);
}

void Trie::insert(const std::string& word) {
    const std::u32string key = normalizeKey(word);
    if (key.empty()) {
        return;
    }

    Node* node = root_.get();
    std::vector<Node*> path{node};
    for (const char32_t character : key) {
        auto& child = node->children[character];
        if (!child) {
            child = std::make_unique<Node>();
        }
        node = child.get();
        path.push_back(node);
    }

    if (!node->hasWord) {
        node->hasWord = true;
        node->wordDisplay = word;
    }

    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        rebuildSuggestions(**it);
    }
}

void Trie::insert(const Patient& patient) {
    insert(patient.fullName, patient.patientId, patient.fullName);
}

void Trie::insert(const std::string& name, const std::string& patientId) {
    insert(name, patientId, name);
}

void Trie::insert(const std::string& keyText,
                  const std::string& patientId,
                  const std::string& displayName) {
    const std::u32string key = normalizeKey(keyText);
    if (key.empty() || patientId.empty()) {
        return;
    }

    const std::string display = displayName.empty() ? keyText : displayName;
    Node* node = root_.get();
    std::vector<Node*> path{node};
    for (const char32_t character : key) {
        auto& child = node->children[character];
        if (!child) {
            child = std::make_unique<Node>();
        }
        node = child.get();
        path.push_back(node);
    }

    const auto existing = node->patientsById.find(patientId);
    if (existing != node->patientsById.end()) {
        removePatientDisplay(*node, existing->second);
        existing->second = display;
    } else {
        node->patientsById.emplace(patientId, display);
    }
    addPatientDisplay(*node, display);

    for (auto it = path.rbegin(); it != path.rend(); ++it) {
        rebuildSuggestions(**it);
    }
}

bool Trie::remove(const std::string& word) {
    const std::u32string key = normalizeKey(word);
    return !key.empty() && removeAt(*root_, key, 0, nullptr);
}

bool Trie::remove(const std::string& name, const std::string& patientId) {
    const std::u32string key = normalizeKey(name);
    if (key.empty() || patientId.empty()) {
        return false;
    }
    return removeAt(*root_, key, 0, &patientId);
}

bool Trie::remove(const Patient& patient) {
    return remove(patient.fullName, patient.patientId);
}

bool Trie::search(const std::string& word) const {
    const std::u32string key = normalizeKey(word);
    if (key.empty()) {
        return false;
    }

    const Node* node = findNode(*root_, key);
    return node && (node->hasWord || !node->patientsById.empty());
}

bool Trie::startsWith(const std::string& prefix) const {
    const std::u32string key = normalizeKey(prefix);
    if (key.empty()) {
        return !empty();
    }
    return findNode(*root_, key) != nullptr;
}

bool Trie::empty() const {
    return isEmpty(*root_);
}

std::vector<std::string> Trie::searchPrefix(const std::string& prefix) const {
    const std::u32string key = normalizeKey(prefix);
    const Node* node = findNode(*root_, key);
    if (!node) {
        return {};
    }

    std::set<std::string> ids;
    collectPatientIds(*node, ids);
    return {ids.begin(), ids.end()};
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix,
                                            std::size_t limit) const {
    if (limit == 0) {
        return {};
    }

    const std::u32string key = normalizeKey(prefix);
    const Node* node = findNode(*root_, key);
    if (!node) {
        return {};
    }

    const std::size_t count = std::min({limit, kMaxSuggestions, node->suggestions.size()});
    std::vector<std::string> result;
    result.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        result.push_back(node->suggestions[i].display);
    }
    return result;
}

const Trie::Node* Trie::findNode(const Node& root, const std::u32string& key) {
    const Node* node = &root;
    for (const char32_t character : key) {
        const auto child = node->children.find(character);
        if (child == node->children.end()) {
            return nullptr;
        }
        node = child->second.get();
    }
    return node;
}

Trie::Node* Trie::findNode(Node& root, const std::u32string& key) {
    Node* node = &root;
    for (const char32_t character : key) {
        const auto child = node->children.find(character);
        if (child == node->children.end()) {
            return nullptr;
        }
        node = child->second.get();
    }
    return node;
}

void Trie::rebuildSuggestions(Node& node) {
    std::vector<Suggestion> candidates;
    candidates.reserve((kMaxSuggestions + 1) +
                       node.children.size() * kMaxSuggestions);

    if (node.hasWord) {
        candidates.push_back({normalizeKey(node.wordDisplay), node.wordDisplay});
    }

    // Chỉ cần xét K nhãn nhỏ nhất ở nút kết thúc để xác định top-K của cây con.
    std::size_t patientCount = 0;
    for (auto it = node.patientDisplayCounts.begin();
         it != node.patientDisplayCounts.end() && patientCount < kMaxSuggestions;
         ++it) {
        if (it->second.empty()) {
            continue;
        }
        candidates.push_back({it->first, it->second.begin()->first});
        ++patientCount;
    }

    for (const auto& [character, child] : node.children) {
        (void)character;
        candidates.insert(candidates.end(),
                          child->suggestions.begin(),
                          child->suggestions.end());
    }

    std::sort(candidates.begin(), candidates.end(),
              [](const Suggestion& left, const Suggestion& right) {
                  if (left.normalizedDisplay != right.normalizedDisplay) {
                      return left.normalizedDisplay < right.normalizedDisplay;
                  }
                  return left.display < right.display;
              });
    if (candidates.size() > kMaxSuggestions) {
        candidates.resize(kMaxSuggestions);
    }
    node.suggestions = std::move(candidates);
}

bool Trie::isEmpty(const Node& node) {
    return !node.hasWord && node.patientsById.empty() && node.children.empty();
}

bool Trie::removeAt(Node& node,
                    const std::u32string& key,
                    std::size_t depth,
                    const std::string* patientId) {
    if (depth == key.size()) {
        if (!patientId) {
            if (!node.hasWord) {
                return false;
            }
            node.hasWord = false;
            node.wordDisplay.clear();
        } else {
            const auto patient = node.patientsById.find(*patientId);
            if (patient == node.patientsById.end()) {
                return false;
            }
            removePatientDisplay(node, patient->second);
            node.patientsById.erase(patient);
        }
    } else {
        const auto child = node.children.find(key[depth]);
        if (child == node.children.end() ||
            !removeAt(*child->second, key, depth + 1, patientId)) {
            return false;
        }
        if (isEmpty(*child->second)) {
            node.children.erase(child);
        }
    }

    rebuildSuggestions(node);
    return true;
}

void Trie::collectPatientIds(const Node& node, std::set<std::string>& ids) {
    for (const auto& [patientId, display] : node.patientsById) {
        (void)display;
        ids.insert(patientId);
    }
    for (const auto& [character, child] : node.children) {
        (void)character;
        collectPatientIds(*child, ids);
    }
}

void Trie::addPatientDisplay(Node& node, const std::string& displayName) {
    const std::u32string normalized = normalizeKey(displayName);
    auto& variants = node.patientDisplayCounts[normalized];
    ++variants[displayName];
}

void Trie::removePatientDisplay(Node& node, const std::string& displayName) {
    const std::u32string normalized = normalizeKey(displayName);
    const auto group = node.patientDisplayCounts.find(normalized);
    if (group == node.patientDisplayCounts.end()) {
        return;
    }

    const auto variant = group->second.find(displayName);
    if (variant == group->second.end()) {
        return;
    }

    if (--variant->second == 0) {
        group->second.erase(variant);
    }
    if (group->second.empty()) {
        node.patientDisplayCounts.erase(group);
    }
}

} // namespace clinic
