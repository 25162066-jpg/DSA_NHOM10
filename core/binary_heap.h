#pragma once
#include "models.h"
#include <cstddef>
#include <vector>
namespace clinic {
// Khoa: Binary Min-Heap cho cấp cứu; priority nhỏ hơn trước, hòa thì arrivalOrder nhỏ hơn.
class BinaryHeap {
public:
    void push(const Visit& visit);
    bool empty() const;
    std::size_t size() const;
    const Visit* top() const;
    bool pop(Visit& result);
private:
    std::vector<Visit> heap_;
    static bool higherPriority(const Visit& a, const Visit& b);
    void siftUp(std::size_t index);
    void siftDown(std::size_t index);
};
}
