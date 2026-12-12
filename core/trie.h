#pragma once
#include <memory>
#include <string>
#include <vector>
namespace clinic {
class Trie {
public:
    Trie();
    void insert(const std::string& word);
    bool search(const std::string& word) const;
    bool startsWith(const std::string& prefix) const;
    std::vector<std::string> autocomplete(const std::string& prefix,std::size_t limit=10) const;
private:
    struct Node {
        bool terminal=false;
        // TODO(Đăng): khai báo children theo bảng ký tự nhóm thống nhất.
    };
    std::unique_ptr<Node> root_;
};
}
