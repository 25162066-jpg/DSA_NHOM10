#pragma once

#include "models.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace clinic {

// Đạt: Indexed Binary Min-Heap cho hàng chờ thường (YC1).
// Duy trì thứ tự theo (priority tăng dần, arrivalOrder tăng dần)
// kết hợp bảng băm tự cài đặt pos_ ánh xạ visitId -> vị trí trong heap_.
class IndexedHeap {
public:
    IndexedHeap();

    // Thêm một lượt khám mới vào hàng chờ; bỏ qua nếu visitId rỗng hoặc đã tồn tại.
    void insert(const Visit& visit);

    bool empty() const;
    std::size_t size() const;

    // Trả về con trỏ tới lượt khám đứng đầu hàng chờ (nullptr nếu rỗng).
    const Visit* top() const;

    // Rút lượt khám đứng đầu hàng chờ ra ngoài qua result.
    bool pop(Visit& result);

    // Cập nhật mức ưu tiên của lượt đang chờ theo visitId và khôi phục tính chất heap.
    bool updatePriority(const std::string& visitId, int newPriority);

    // Xóa một lượt đang chờ bất kỳ theo visitId mà vẫn bảo toàn tính chất heap.
    bool remove(const std::string& visitId);

    // Kiểm tra nhanh sự tồn tại của visitId trong hàng chờ.
    bool contains(const std::string& visitId) const;

    // Tra cứu lượt đang chờ theo visitId (nullptr nếu không tồn tại).
    const Visit* findByVisitId(const std::string& visitId) const;

private:
    // Bảng băm địa chỉ mở tự cài đặt (linear probing + tombstone) ánh xạ visitId -> index.
    class IndexMap {
    public:
        IndexMap();

        bool find(const std::string& key, std::size_t& outIndex) const;
        bool contains(const std::string& key) const;
        void set(const std::string& key, std::size_t index);
        bool erase(const std::string& key);
        std::size_t size() const;

    private:
        enum class SlotState : std::uint8_t {
            Empty,
            Occupied,
            Deleted
        };

        struct Slot {
            std::string key;
            std::size_t index = 0;
            SlotState state = SlotState::Empty;
        };

        std::vector<Slot> table_;
        std::size_t count_ = 0;
        std::size_t tombstones_ = 0;

        static std::size_t hashKey(const std::string& key);
        void rehash(std::size_t newCapacity);
    };

    std::vector<Visit> heap_;
    IndexMap pos_;

    static bool earlier(const Visit& a, const Visit& b);
    void swapNodes(std::size_t i, std::size_t j);
    void siftUp(std::size_t index);
    void siftDown(std::size_t index);
};

} // namespace clinic
