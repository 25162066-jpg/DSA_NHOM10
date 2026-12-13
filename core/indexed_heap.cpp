#include "indexed_heap.h"

#include <utility>

namespace clinic {

using std::move;
using std::size_t;
using std::string;
using std::swap;
using std::uint64_t;
using std::vector;

namespace {
constexpr size_t INITIAL_INDEX_MAP_CAPACITY = 16;
constexpr size_t INVALID_SLOT = static_cast<size_t>(-1);
} // namespace

IndexedHeap::IndexMap::IndexMap() : table_(INITIAL_INDEX_MAP_CAPACITY) {}

size_t IndexedHeap::IndexMap::hashKey(const string& key) {
    // FNV-1a 64-bit kết hợp bước trộn bit để phân bố đều ngay cả khi mask theo lũy thừa của 2.
    uint64_t hash = 14695981039346656037ULL;
    for (unsigned char ch : key) {
        hash ^= ch;
        hash *= 1099511628211ULL;
    }
    hash ^= (hash >> 33);
    hash *= 0xff51afd7ed558ccdULL;
    hash ^= (hash >> 33);
    return static_cast<size_t>(hash);
}

void IndexedHeap::IndexMap::rehash(size_t newCapacity) {
    vector<Slot> newTable(newCapacity);
    const size_t mask = newCapacity - 1;

    for (Slot& oldSlot : table_) {
        if (oldSlot.state != SlotState::Occupied) {
            continue;
        }
        size_t idx = hashKey(oldSlot.key) & mask;
        while (newTable[idx].state == SlotState::Occupied) {
            idx = (idx + 1) & mask;
        }
        newTable[idx].key = move(oldSlot.key);
        newTable[idx].index = oldSlot.index;
        newTable[idx].state = SlotState::Occupied;
    }

    table_ = move(newTable);
    tombstones_ = 0;
}

bool IndexedHeap::IndexMap::find(const string& key, size_t& outIndex) const {
    const size_t mask = table_.size() - 1;
    size_t idx = hashKey(key) & mask;

    while (table_[idx].state != SlotState::Empty) {
        if (table_[idx].state == SlotState::Occupied && table_[idx].key == key) {
            outIndex = table_[idx].index;
            return true;
        }
        idx = (idx + 1) & mask;
    }
    return false;
}

bool IndexedHeap::IndexMap::contains(const string& key) const {
    size_t unused = 0;
    return find(key, unused);
}

void IndexedHeap::IndexMap::set(const string& key, size_t index) {
    const size_t mask = table_.size() - 1;
    size_t idx = hashKey(key) & mask;
    size_t firstDeleted = INVALID_SLOT;

    // Nếu khóa đã tồn tại (vd: khi swapNodes), cập nhật vị trí tại chỗ mà không rehash.
    while (table_[idx].state != SlotState::Empty) {
        if (table_[idx].state == SlotState::Occupied && table_[idx].key == key) {
            table_[idx].index = index;
            return;
        }
        if (table_[idx].state == SlotState::Deleted && firstDeleted == INVALID_SLOT) {
            firstDeleted = idx;
        }
        idx = (idx + 1) & mask;
    }

    // Dọn tombstone hoặc mở rộng bảng khi mật độ lấp đầy vượt ngưỡng 70%.
    if ((count_ + tombstones_ + 1) * 10 > table_.size() * 7) {
        const size_t nextCapacity =
            (count_ * 2 >= table_.size()) ? (table_.size() * 2) : table_.size();
        rehash(nextCapacity);

        const size_t newMask = table_.size() - 1;
        idx = hashKey(key) & newMask;
        while (table_[idx].state == SlotState::Occupied) {
            idx = (idx + 1) & newMask;
        }
        firstDeleted = INVALID_SLOT;
    }

    const size_t target = (firstDeleted != INVALID_SLOT) ? firstDeleted : idx;
    if (table_[target].state == SlotState::Deleted) {
        --tombstones_;
    }
    table_[target].key = key;
    table_[target].index = index;
    table_[target].state = SlotState::Occupied;
    ++count_;
}

bool IndexedHeap::IndexMap::erase(const string& key) {
    const size_t mask = table_.size() - 1;
    size_t idx = hashKey(key) & mask;

    while (table_[idx].state != SlotState::Empty) {
        if (table_[idx].state == SlotState::Occupied && table_[idx].key == key) {
            table_[idx].key.clear();
            table_[idx].index = 0;
            table_[idx].state = SlotState::Deleted;
            --count_;
            ++tombstones_;
            return true;
        }
        idx = (idx + 1) & mask;
    }
    return false;
}

size_t IndexedHeap::IndexMap::size() const {
    return count_;
}

IndexedHeap::IndexedHeap() = default;

bool IndexedHeap::earlier(const Visit& a, const Visit& b) {
    if (a.priority != b.priority) {
        return a.priority < b.priority;
    }
    if (a.arrivalOrder != b.arrivalOrder) {
        return a.arrivalOrder < b.arrivalOrder;
    }
    return a.visitId < b.visitId;
}

void IndexedHeap::swapNodes(size_t i, size_t j) {
    if (i == j) {
        return;
    }
    swap(heap_[i], heap_[j]);
    pos_.set(heap_[i].visitId, i);
    pos_.set(heap_[j].visitId, j);
}

void IndexedHeap::siftUp(size_t index) {
    if (index >= heap_.size()) {
        return;
    }
    while (index > 0) {
        const size_t parent = (index - 1) / 2;
        if (!earlier(heap_[index], heap_[parent])) {
            break;
        }
        swapNodes(index, parent);
        index = parent;
    }
}

void IndexedHeap::siftDown(size_t index) {
    const size_t n = heap_.size();
    while (true) {
        const size_t left = 2 * index + 1;
        if (left >= n) {
            break;
        }
        size_t best = left;
        const size_t right = left + 1;
        if (right < n && earlier(heap_[right], heap_[left])) {
            best = right;
        }
        if (!earlier(heap_[best], heap_[index])) {
            break;
        }
        swapNodes(index, best);
        index = best;
    }
}

void IndexedHeap::insert(const Visit& visit) {
    if (visit.visitId.empty() || pos_.contains(visit.visitId)) {
        return;
    }
    const size_t idx = heap_.size();
    heap_.push_back(visit);
    pos_.set(heap_.back().visitId, idx);
    siftUp(idx);
}

bool IndexedHeap::empty() const {
    return heap_.empty();
}

size_t IndexedHeap::size() const {
    return heap_.size();
}

const Visit* IndexedHeap::top() const {
    return heap_.empty() ? nullptr : &heap_.front();
}

bool IndexedHeap::pop(Visit& result) {
    if (heap_.empty()) {
        return false;
    }
    result = heap_.front();
    const size_t lastIdx = heap_.size() - 1;
    if (lastIdx > 0) {
        swapNodes(0, lastIdx);
    }
    pos_.erase(result.visitId);
    heap_.pop_back();
    if (!heap_.empty()) {
        siftDown(0);
    }
    return true;
}

bool IndexedHeap::updatePriority(const string& visitId, int newPriority) {
    size_t idx = 0;
    if (!pos_.find(visitId, idx)) {
        return false;
    }
    const int oldPriority = heap_[idx].priority;
    if (oldPriority == newPriority) {
        return true;
    }
    heap_[idx].priority = newPriority;
    if (newPriority < oldPriority) {
        siftUp(idx);
    } else {
        siftDown(idx);
    }
    return true;
}

bool IndexedHeap::remove(const string& visitId) {
    size_t idx = 0;
    if (!pos_.find(visitId, idx)) {
        return false;
    }
    const size_t lastIdx = heap_.size() - 1;
    if (idx != lastIdx) {
        swapNodes(idx, lastIdx);
    }
    pos_.erase(visitId);
    heap_.pop_back();

    // Phần tử mới chuyển vào vị trí idx có thể nhỏ hơn cha hoặc lớn hơn con.
    if (idx < heap_.size()) {
        if (idx > 0 && earlier(heap_[idx], heap_[(idx - 1) / 2])) {
            siftUp(idx);
        } else {
            siftDown(idx);
        }
    }
    return true;
}

bool IndexedHeap::contains(const string& visitId) const {
    return pos_.contains(visitId);
}

const Visit* IndexedHeap::findByVisitId(const string& visitId) const {
    size_t idx = 0;
    if (!pos_.find(visitId, idx)) {
        return nullptr;
    }
    return &heap_[idx];
}

} // namespace clinic
