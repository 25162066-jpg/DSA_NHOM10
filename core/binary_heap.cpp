#include "binary_heap.h"
namespace clinic {
void BinaryHeap::push(const Visit&) { /* TODO(Khoa): push + siftUp */ }
bool BinaryHeap::empty() const { return heap_.empty(); }
std::size_t BinaryHeap::size() const { return heap_.size(); }
const Visit* BinaryHeap::top() const { return heap_.empty()?nullptr:&heap_.front(); }
bool BinaryHeap::pop(Visit&) { /* TODO(Khoa): pop root + siftDown */ return false; }
bool BinaryHeap::higherPriority(const Visit&, const Visit&) { /* TODO(Khoa) */ return false; }
void BinaryHeap::siftUp(std::size_t) { /* TODO(Khoa) */ }
void BinaryHeap::siftDown(std::size_t) { /* TODO(Khoa) */ }
}
