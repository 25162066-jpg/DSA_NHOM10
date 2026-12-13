#include "../core/indexed_heap.h"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using clinic::IndexedHeap;
using clinic::Visit;
using std::cout;
using std::min_element;
using std::mt19937;
using std::ptrdiff_t;
using std::size_t;
using std::sort;
using std::string;
using std::to_string;
using std::vector;
using std::chrono::duration_cast;
using std::chrono::milliseconds;
using std::chrono::steady_clock;

namespace {

Visit makeVisit(const string& visitId,
                const string& patientId,
                int priority,
                long long arrivalOrder,
                const string& dept = "NOI") {
    Visit v;
    v.visitId = visitId;
    v.patientId = patientId;
    v.departmentId = dept;
    v.priority = priority;
    v.arrivalOrder = arrivalOrder;
    return v;
}

bool refEarlier(const Visit& a, const Visit& b) {
    if (a.priority != b.priority) {
        return a.priority < b.priority;
    }
    if (a.arrivalOrder != b.arrivalOrder) {
        return a.arrivalOrder < b.arrivalOrder;
    }
    return a.visitId < b.visitId;
}

void testEmptyAndMissingCases() {
    IndexedHeap h;
    assert(h.empty());
    assert(h.size() == 0);
    assert(h.top() == nullptr);
    assert(!h.contains("V001"));
    assert(h.findByVisitId("V001") == nullptr);

    Visit out;
    assert(!h.pop(out));
    assert(!h.updatePriority("V001", 1));
    assert(!h.remove("V001"));
}

void testInvalidAndDuplicateInserts() {
    IndexedHeap h;
    // Bỏ qua visitId rỗng.
    h.insert(makeVisit("", "BN000", 0, 1));
    assert(h.empty());

    h.insert(makeVisit("V001", "BN001", 2, 10));
    // Bỏ qua chèn trùng visitId, không ghi đè bản ghi cũ.
    h.insert(makeVisit("V001", "BN999", 0, 1));
    assert(h.size() == 1);
    const Visit* top = h.top();
    assert(top != nullptr);
    assert(top->patientId == "BN001");
    assert(top->priority == 2);
    assert(top->arrivalOrder == 10);

    // Sau khi rút ra, có thể dùng lại visitId đó.
    Visit popped;
    assert(h.pop(popped));
    assert(h.empty());
    h.insert(makeVisit("V001", "BN002", 1, 20));
    assert(h.size() == 1);
    assert(h.top()->patientId == "BN002");
}

void testFifoAndPriorityOrdering() {
    IndexedHeap h;
    h.insert(makeVisit("V5", "BN5", 0, 5));
    h.insert(makeVisit("V2", "BN2", 0, 2));
    h.insert(makeVisit("V9", "BN9", 0, 9));
    h.insert(makeVisit("V1", "BN1", 0, 1));
    h.insert(makeVisit("V3", "BN3", 0, 3));

    const long long expectedOrder[] = {1, 2, 3, 5, 9};
    for (long long ord : expectedOrder) {
        assert(h.top() != nullptr);
        assert(h.top()->arrivalOrder == ord);
        Visit v;
        assert(h.pop(v));
        assert(v.arrivalOrder == ord);
    }
    assert(h.empty());

    // Trộn nhiều mức priority + hòa priority phân xử theo arrivalOrder.
    h.insert(makeVisit("A", "P1", 3, 1));
    h.insert(makeVisit("B", "P2", 1, 4));
    h.insert(makeVisit("C", "P3", 1, 2));
    h.insert(makeVisit("D", "P4", 2, 3));

    const string expectedIds[] = {"C", "B", "D", "A"};
    for (const string& id : expectedIds) {
        Visit v;
        assert(h.pop(v));
        assert(v.visitId == id);
    }
}

void testUpdatePriorityUpDownAndNoOp() {
    IndexedHeap h;
    h.insert(makeVisit("V1", "BN1", 5, 1));
    h.insert(makeVisit("V2", "BN2", 5, 2));
    h.insert(makeVisit("V3", "BN3", 5, 3));
    h.insert(makeVisit("V4", "BN4", 5, 4));
    h.insert(makeVisit("V5", "BN5", 5, 5));

    // Đẩy phần tử cuối lên đầu (siftUp).
    assert(h.updatePriority("V5", 1));
    assert(h.top()->visitId == "V5");
    assert(h.findByVisitId("V5")->priority == 1);

    // Giảm ưu tiên đầu hàng xuống cuối (siftDown).
    assert(h.updatePriority("V5", 10));
    assert(h.top()->visitId == "V1");

    // Cập nhật giữ nguyên giá trị hiện tại.
    assert(h.updatePriority("V3", 5));
    assert(h.findByVisitId("V3")->priority == 5);

    // Cập nhật phần tử không tồn tại.
    assert(!h.updatePriority("UNKNOWN", 1));

    // Kiểm tra lại toàn bộ thứ tự xuất ra sau các lần swap.
    const string expected[] = {"V1", "V2", "V3", "V4", "V5"};
    for (const string& id : expected) {
        Visit v;
        assert(h.pop(v));
        assert(v.visitId == id);
    }
}

void testRemoveArbitraryNeedsSiftUpAndSiftDown() {
    // Trường hợp 1: xóa nút ở nhánh trái khiến phần tử cuối (nhánh phải, nhỏ hơn)
    // được swap vào và phải siftUp lên trên cha.
    {
        IndexedHeap h;
        h.insert(makeVisit("N0", "P0", 1, 1));
        h.insert(makeVisit("N1", "P1", 10, 2));
        h.insert(makeVisit("N2", "P2", 2, 3));
        h.insert(makeVisit("N3", "P3", 20, 4));
        h.insert(makeVisit("N4", "P4", 25, 5));
        h.insert(makeVisit("N5", "P5", 3, 6));
        h.insert(makeVisit("N6", "P6", 4, 7));

        assert(h.remove("N4"));
        assert(!h.contains("N4"));
        assert(h.size() == 6);

        // N6 (priority 4) phải leo lên trên N1 (priority 10).
        const string expected[] = {"N0", "N2", "N5", "N6", "N1", "N3"};
        for (const string& id : expected) {
            Visit v;
            assert(h.pop(v));
            assert(v.visitId == id);
        }
        assert(h.empty());
    }

    // Trường hợp 2: xóa phần tử ở giữa khiến phần tử cuối lớn hơn con và phải siftDown.
    {
        IndexedHeap h;
        h.insert(makeVisit("A", "PA", 1, 1));
        h.insert(makeVisit("B", "PB", 2, 2));
        h.insert(makeVisit("C", "PC", 10, 3));
        h.insert(makeVisit("D", "PD", 5, 4));
        h.insert(makeVisit("E", "PE", 6, 5));
        h.insert(makeVisit("F", "PF", 20, 6));
        h.insert(makeVisit("G", "PG", 30, 7));

        assert(h.remove("B"));
        assert(h.remove("A"));
        assert(!h.remove("A")); // Xóa lần 2 phải trả về false.

        const string expected[] = {"D", "E", "C", "F", "G"};
        for (const string& id : expected) {
            Visit v;
            assert(h.pop(v));
            assert(v.visitId == id);
        }
        assert(h.empty());
    }
}

void testRandomizedAgainstReferenceOracle() {
    IndexedHeap h;
    vector<Visit> ref;
    mt19937 rng(20261213);

    long long nextArrival = 1;
    int nextId = 1;

    for (int step = 0; step < 3000; ++step) {
        const int op = static_cast<int>(rng() % 5);

        if (op == 0 || op == 1 || ref.empty()) {
            const string vid = "V" + to_string(nextId++);
            const string pid = "BN" + to_string(nextId);
            const int prio = static_cast<int>(rng() % 10);
            const Visit v = makeVisit(vid, pid, prio, nextArrival++);
            h.insert(v);
            ref.push_back(v);
        } else if (op == 2) {
            auto minIt = min_element(ref.begin(), ref.end(), refEarlier);
            Visit expected = *minIt;
            ref.erase(minIt);

            Visit actual;
            assert(h.pop(actual));
            assert(actual.visitId == expected.visitId);
            assert(actual.priority == expected.priority);
            assert(actual.arrivalOrder == expected.arrivalOrder);
        } else if (op == 3) {
            const size_t pick = static_cast<size_t>(rng() % ref.size());
            const string vid = ref[pick].visitId;
            const int newPrio = static_cast<int>(rng() % 10);

            assert(h.updatePriority(vid, newPrio));
            ref[pick].priority = newPrio;
        } else {
            const size_t pick = static_cast<size_t>(rng() % ref.size());
            const string vid = ref[pick].visitId;

            assert(h.remove(vid));
            ref.erase(ref.begin() + static_cast<ptrdiff_t>(pick));
            assert(!h.contains(vid));
            assert(h.findByVisitId(vid) == nullptr);
        }

        assert(h.size() == ref.size());
        assert(h.empty() == ref.empty());
        if (ref.empty()) {
            assert(h.top() == nullptr);
        } else {
            auto minIt = min_element(ref.begin(), ref.end(), refEarlier);
            const Visit* top = h.top();
            assert(top != nullptr);
            assert(top->visitId == minIt->visitId);
            assert(top->priority == minIt->priority);

            // Kiểm tra ngẫu nhiên tính nhất quán của pos_ qua findByVisitId.
            const size_t probe = static_cast<size_t>(rng() % ref.size());
            const Visit* found = h.findByVisitId(ref[probe].visitId);
            assert(found != nullptr);
            assert(found->visitId == ref[probe].visitId);
            assert(found->priority == ref[probe].priority);
            assert(found->arrivalOrder == ref[probe].arrivalOrder);
        }
    }

    // Rút sạch phần còn lại để kiểm tra toàn bộ thứ tự.
    sort(ref.begin(), ref.end(), refEarlier);
    for (const Visit& expected : ref) {
        Visit actual;
        assert(h.pop(actual));
        assert(actual.visitId == expected.visitId);
    }
    assert(h.empty());
}

void runScaleBenchmark(size_t n) {
    IndexedHeap h;
    mt19937 rng(42);

    const auto t0 = steady_clock::now();
    for (size_t i = 0; i < n; ++i) {
        const string vid = "V" + to_string(i);
        const string pid = "BN" + to_string(i);
        const int prio = static_cast<int>(rng() % 5);
        h.insert(makeVisit(vid, pid, prio, static_cast<long long>(i)));
    }
    const auto t1 = steady_clock::now();

    const size_t ops = n / 5;
    for (size_t i = 0; i < ops; ++i) {
        const string vid = "V" + to_string((i * 7) % n);
        if (i % 2 == 0) {
            h.updatePriority(vid, static_cast<int>(rng() % 5));
        } else {
            h.remove(vid);
        }
    }
    const auto t2 = steady_clock::now();

    Visit prev;
    bool hasPrev = false;
    while (!h.empty()) {
        Visit cur;
        assert(h.pop(cur));
        if (hasPrev) {
            assert(!refEarlier(cur, prev));
        }
        prev = cur;
        hasPrev = true;
    }
    const auto t3 = steady_clock::now();

    const auto insertMs = duration_cast<milliseconds>(t1 - t0).count();
    const auto churnMs = duration_cast<milliseconds>(t2 - t1).count();
    const auto popMs = duration_cast<milliseconds>(t3 - t2).count();
    cout << "[Benchmark N=" << n << "] insert=" << insertMs << "ms, "
         << "update/remove(" << ops << ")=" << churnMs << "ms, "
         << "popAll=" << popMs << "ms\n";
}

} // namespace

int main() {
    testEmptyAndMissingCases();
    testInvalidAndDuplicateInserts();
    testFifoAndPriorityOrdering();
    testUpdatePriorityUpDownAndNoOp();
    testRemoveArbitraryNeedsSiftUpAndSiftDown();
    testRandomizedAgainstReferenceOracle();
    cout << "All IndexedHeap unit & fuzz tests passed!\n";

    runScaleBenchmark(10000);
    runScaleBenchmark(100000);
    return 0;
}
