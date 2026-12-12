#include "indexed_heap.h"
namespace clinic {
void IndexedHeap::insert(const Visit&) { /* TODO(Đạt) */ }
bool IndexedHeap::empty() const { return heap_.empty(); }
std::size_t IndexedHeap::size() const { return heap_.size(); }
const Visit* IndexedHeap::top() const { return heap_.empty()?nullptr:&heap_.front(); }
bool IndexedHeap::pop(Visit&) { /* TODO(Đạt) */ return false; }
bool IndexedHeap::updatePriority(const std::string&,int) { /* TODO(Đạt) */ return false; }
bool IndexedHeap::remove(const std::string&) { /* TODO(Đạt) */ return false; }
bool IndexedHeap::earlier(const Visit&,const Visit&) { /* TODO(Đạt) */ return false; }
void IndexedHeap::swapNodes(std::size_t,std::size_t) { /* TODO(Đạt): cập nhật pos_ */ }
void IndexedHeap::siftUp(std::size_t) { /* TODO(Đạt) */ }
void IndexedHeap::siftDown(std::size_t) { /* TODO(Đạt) */ }
}
