#pragma once
#include "models.h"
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>
namespace clinic {
// Đạt: Indexed Heap. pos_ ánh xạ visitId -> index.
// Nếu đề cấm STL map, thay pos_ bằng bảng băm nhóm tự cài.
class IndexedHeap {
public:
    void insert(const Visit& visit);
    bool empty() const;
    std::size_t size() const;
    const Visit* top() const;
    bool pop(Visit& result);
    bool updatePriority(const std::string& visitId, int newPriority);
    bool remove(const std::string& visitId);
private:
    std::vector<Visit> heap_;
    std::unordered_map<std::string,std::size_t> pos_;
    static bool earlier(const Visit& a, const Visit& b);
    void swapNodes(std::size_t i, std::size_t j);
    void siftUp(std::size_t index);
    void siftDown(std::size_t index);
};
}
