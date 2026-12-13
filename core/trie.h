#pragma once

#include "models.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace clinic {

class Trie {
public:
    Trie();

    // Thêm mục văn bản độc lập, phù hợp với tên thuốc hoặc mã bệnh.
    void insert(const std::string& word);

    // Thêm bệnh nhân theo tên; patientId được lưu ở nút kết thúc.
    void insert(const Patient& patient);
    void insert(const std::string& name, const std::string& patientId);

    // Thêm alias cho bệnh nhân, ví dụ số điện thoại; displayName là tên hiển thị.
    void insert(const std::string& key,
                const std::string& patientId,
                const std::string& displayName);

    bool remove(const std::string& word);
    bool remove(const std::string& name, const std::string& patientId);
    bool remove(const Patient& patient);

    bool search(const std::string& word) const;
    bool startsWith(const std::string& prefix) const;
    bool empty() const;

    // Trả về các mã bệnh nhân có tên/alias bắt đầu bằng prefix.
    std::vector<std::string> searchPrefix(const std::string& prefix) const;

    // Trả về tối đa 10 nhãn gợi ý, sắp theo tên không phân biệt dấu/hoa thường.
    std::vector<std::string> autocomplete(
        const std::string& prefix,
        std::size_t limit = 10) const;

private:
    static constexpr std::size_t kMaxSuggestions = 10;

    struct Suggestion {
        std::u32string normalizedDisplay;
        std::string display;
    };

    struct Node {
        std::map<char32_t, std::unique_ptr<Node>> children;
        bool hasWord = false;
        std::string wordDisplay;
        std::map<std::string, std::string> patientsById;
        std::map<std::u32string, std::map<std::string, std::size_t>> patientDisplayCounts;
        std::vector<Suggestion> suggestions;
    };

    static std::u32string normalizeKey(const std::string& text);
    static const Node* findNode(const Node& root, const std::u32string& key);
    static Node* findNode(Node& root, const std::u32string& key);
    static void rebuildSuggestions(Node& node);
    static bool isEmpty(const Node& node);
    static bool removeAt(Node& node,
                         const std::u32string& key,
                         std::size_t depth,
                         const std::string* patientId);
    static void collectPatientIds(const Node& node, std::set<std::string>& ids);
    static void addPatientDisplay(Node& node, const std::string& displayName);
    static void removePatientDisplay(Node& node, const std::string& displayName);

    std::unique_ptr<Node> root_;
};

} // namespace clinic
