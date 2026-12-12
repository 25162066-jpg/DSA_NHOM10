# INTERFACE CONTRACT
## Clinic Management System – DSA Group Project

**Version:** 1.0  
**Language:** C++17  
**Architecture:** Presentation – DSA Core – Persistence

---

## 1. Mục đích

Tài liệu này quy định interface chung giữa các module trong project.

Mọi thành viên phải tuân thủ các quy ước về:
- Tên class, tên hàm và tên biến.
- Kiểu dữ liệu đầu vào và đầu ra.
- Trách nhiệm của từng module.
- Quy tắc xử lý lỗi và dữ liệu không tồn tại.
- Cách các module giao tiếp với nhau.

Không tự ý thay đổi interface đã thống nhất nếu chưa trao đổi với nhóm.

## 2. Quy ước lập trình chung

| Thành phần | Quy ước | Ví dụ |
|---|---|---|
| Class / Struct | PascalCase | `ClinicEngine` |
| Function | camelCase | `findPatient()` |
| Variable | camelCase | `patientId` |
| Constant | UPPER_SNAKE_CASE | `MAX_PATIENTS` |
| Header file | snake_case | `clinic_engine.h` |
| Source file | snake_case | `clinic_engine.cpp` |

### 2.1. Kiểu dữ liệu chung

- Sử dụng C++17.
- Sử dụng `std::string` cho mã định danh và văn bản.
- Sử dụng `std::vector<T>` cho danh sách kết quả.
- Sử dụng `std::optional<T>` khi kết quả có thể không tồn tại.
- Sử dụng `const T&` khi truyền đối tượng chỉ đọc để tránh sao chép không cần thiết.
- Sử dụng `bool` cho các thao tác thành công/thất bại.
- Không sử dụng `NULL`; sử dụng `nullptr` khi cần con trỏ rỗng.

### 2.2. Quy ước kết quả

| Tình huống | Cách xử lý |
|---|---|
| Tìm thấy dữ liệu | Trả về dữ liệu |
| Không tìm thấy | Trả về `std::nullopt` hoặc `nullptr` theo interface |
| Thêm thành công | Trả về `true` |
| Thêm thất bại / trùng mã | Trả về `false` |
| Xóa thành công | Trả về `true` |
| Xóa dữ liệu không tồn tại | Trả về `false` |
| Dữ liệu đầu vào không hợp lệ | Trả về `false` hoặc ném exception theo hợp đồng của hàm |

Không tự ý thay đổi kiểu trả về giữa các module.

---

## 3. Models – Định nghĩa dữ liệu chung

**File:** `core/models.h`

Đây là nơi định nghĩa các kiểu dữ liệu được sử dụng chung. Không tạo lại các struct tương tự trong từng module.

```cpp
#pragma once

#include <string>
#include <chrono>

using Timestamp = std::chrono::system_clock::time_point;

struct Patient {
    std::string patientId;
    std::string fullName;
    std::string phone;
    int age;
};

struct Appointment {
    std::string appointmentId;
    std::string patientId;
    std::string doctorId;

    Timestamp startTime;
    Timestamp endTime;
};

struct EmergencyEntry {
    std::string patientId;
    int priority;
    unsigned long long arrivalOrder;
};

struct WaitEntry {
    std::string patientId;
    unsigned long long arrivalOrder;
};
```

**Lưu ý:**
- Các trường dữ liệu có thể được mở rộng nếu CSV hoặc nghiệp vụ thực tế yêu cầu.
- `patientId` là mã định danh duy nhất của bệnh nhân.
- `appointmentId` là mã định danh duy nhất của lịch hẹn.
- `arrivalOrder` ghi nhận thứ tự bệnh nhân được đưa vào hàng chờ.
- `Timestamp` biểu diễn ngày giờ đầy đủ, bao gồm cả ngày và thời gian trong ngày.

---

## 4. DSA Core – Data Structures

### 4.1. HashTable – MC1: Tra cứu hồ sơ bệnh nhân

**Files:** `hash_table.h`, `hash_table.cpp`

**Nhiệm vụ:** Lưu trữ và tra cứu hồ sơ bệnh nhân theo `patientId`.

Interface:

```cpp
class HashTable {
public:
    bool insert(
        const std::string& key,
        const Patient& patient
    );

    Patient* find(const std::string& key);

    const Patient* find(const std::string& key) const;

    bool remove(const std::string& key);

    bool contains(const std::string& key) const;

    size_t size() const;

    bool empty() const;
};
```

Quy ước:
- Key của HashTable là `patientId`.
- Không cho phép hai hồ sơ có cùng key.
- `find()` trả về `nullptr` nếu không tìm thấy.
- Con trỏ trả về chỉ được sử dụng khi phần tử còn tồn tại trong HashTable; không giữ con trỏ qua thao tác xóa phần tử tương ứng.

### 4.2. BinaryHeap – MC2: Ưu tiên bệnh nhân cấp cứu

**Files:** `binary_heap.h`, `binary_heap.cpp`

**Nhiệm vụ:** Quản lý bệnh nhân cấp cứu theo mức độ ưu tiên.

Interface:

```cpp
class BinaryHeap {
public:
    void push(const EmergencyEntry& entry);

    std::optional<EmergencyEntry> top() const;

    std::optional<EmergencyEntry> pop();

    bool empty() const;

    size_t size() const;
};
```

Quy ước ưu tiên:

1. Số `priority` càng nhỏ thì mức độ khẩn cấp càng cao.
2. Nếu hai bệnh nhân có cùng `priority`, bệnh nhân đến trước được phục vụ trước.
3. `arrivalOrder` được sử dụng để phân biệt thứ tự đến.
4. `top()` chỉ xem phần tử đầu tiên, không xóa.
5. `pop()` lấy và xóa phần tử có mức ưu tiên cao nhất.
6. Heap rỗng thì `top()` và `pop()` trả về `std::nullopt`.

Ví dụ:

| Bệnh nhân | Priority | Arrival Order |
|---|---:|---:|
| BN001 | 1 | 3 |
| BN002 | 2 | 1 |
| BN003 | 1 | 5 |

Thứ tự phục vụ: BN001 → BN003 → BN002.

### 4.3. IndexedHeap – YC1: Hàng chờ bệnh nhân thường

**Files:** `indexed_heap.h`, `indexed_heap.cpp`

**Nhiệm vụ:** Quản lý hàng chờ FIFO và hỗ trợ tìm/xóa bệnh nhân theo mã định danh.

Interface:

```cpp
class IndexedHeap {
public:
    bool insert(
        const std::string& key,
        const WaitEntry& entry
    );

    std::optional<WaitEntry> peekMin() const;

    std::optional<WaitEntry> extractMin();

    bool removeByKey(const std::string& key);

    bool containsKey(const std::string& key) const;

    bool empty() const;

    size_t size() const;
};
```

Quy ước:
- `key` là `patientId`.
- Heap sắp xếp theo `arrivalOrder` tăng dần.
- Bệnh nhân đến trước được phục vụ trước.
- Không cho phép một bệnh nhân xuất hiện hai lần trong cùng hàng chờ.
- `removeByKey()` cho phép xóa bệnh nhân đang chờ bằng mã bệnh nhân.
- Cấu trúc dữ liệu phải duy trì ánh xạ giữa key và vị trí phần tử trong heap.
- Không tự ý thay đổi thứ tự FIFO khi xóa một bệnh nhân khác.

### 4.4. Trie – YC2: Tìm kiếm tiền tố tên bệnh nhân

**Files:** `trie.h`, `trie.cpp`

**Nhiệm vụ:** Hỗ trợ tìm kiếm bệnh nhân dựa trên phần đầu tên.

Interface:

```cpp
class Trie {
public:
    void insert(
        const std::string& name,
        const std::string& patientId
    );

    std::vector<std::string> searchPrefix(
        const std::string& prefix
    ) const;

    bool remove(
        const std::string& name,
        const std::string& patientId
    );

    bool startsWith(const std::string& prefix) const;

    bool empty() const;
};
```

Quy ước:
- Một tên có thể tương ứng với nhiều `patientId`.
- `searchPrefix()` trả về danh sách mã bệnh nhân có tên phù hợp.
- Không tìm thấy kết quả thì trả về vector rỗng.
- Khi một bệnh nhân bị xóa hoặc đổi tên, Trie phải được cập nhật tương ứng.
- Việc chuẩn hóa tên phải thống nhất trước khi insert và search.
- Không sử dụng cách chuyển chữ hoa/thường theo từng byte đối với chuỗi UTF-8 tiếng Việt.

### 4.5. AppointmentScheduler – YC3: Quản lý và kiểm tra lịch hẹn

**Files:** `appointment_scheduler.h`, `appointment_scheduler.cpp`

**Nhiệm vụ:** Quản lý lịch hẹn và phát hiện lịch khám bị trùng thời gian.

Interface:

```cpp
class AppointmentScheduler {
public:
    bool addAppointment(const Appointment& appointment);

    bool removeAppointment(
        const std::string& appointmentId
    );

    bool hasConflict(
        const std::string& doctorId,
        Timestamp startTime,
        Timestamp endTime
    ) const;

    std::vector<Appointment> getAppointments(
        const std::string& doctorId
    ) const;
};
```

Quy ước:
- Chỉ kiểm tra xung đột lịch của cùng một bác sĩ.
- `startTime` phải nhỏ hơn `endTime`.
- Không cho phép hai lịch hẹn có cùng `appointmentId`.
- Không cho phép thêm lịch hẹn bị trùng thời gian.
- Hai khoảng thời gian sử dụng quy ước nửa mở `[startTime, endTime)`.

Điều kiện hai lịch bị trùng:

```cpp
newStart < existingEnd &&
existingStart < newEnd
```

Ví dụ:
- 09:00–10:00 và 09:30–10:30: bị trùng.
- 09:00–10:00 và 10:00–11:00: không bị trùng.
- 09:00–11:00 và 09:30–10:00: bị trùng.

---

## 5. ClinicEngine – Business Logic

**Files:** `clinic_engine.h`, `clinic_engine.cpp`

**Nhiệm vụ:** Là trung tâm điều phối nghiệp vụ, kết nối các cấu trúc dữ liệu và cung cấp interface cho Presentation.

Presentation chỉ được gọi các chức năng nghiệp vụ thông qua `ClinicEngine`, không thao tác trực tiếp với các cấu trúc dữ liệu.

Interface:

```cpp
class ClinicEngine {
public:
    // Patient management
    bool registerPatient(const Patient& patient);

    std::optional<Patient> findPatient(
        const std::string& patientId
    ) const;

    bool removePatient(const std::string& patientId);

    // Emergency queue
    bool addEmergencyPatient(
        const std::string& patientId,
        int priority
    );

    // Regular waiting queue
    bool addRegularPatient(
        const std::string& patientId
    );

    bool removeFromWaitingList(
        const std::string& patientId
    );

    // Patient calling
    std::optional<Patient> callNextPatient();

    // Prefix search
    std::vector<Patient> getPatientsByPrefix(
        const std::string& prefix
    ) const;

    // Appointment management
    bool bookAppointment(const Appointment& appointment);

    bool cancelAppointment(
        const std::string& appointmentId
    );
};
```

### 5.1. Quy tắc nghiệp vụ

**Đăng ký bệnh nhân**
- Mỗi bệnh nhân phải có `patientId` duy nhất.
- Không đăng ký hai hồ sơ có cùng mã.

**Thêm bệnh nhân vào hàng chờ**
- Bệnh nhân phải tồn tại trong hệ thống.
- Không cho phép một bệnh nhân nằm đồng thời trong hàng cấp cứu và hàng thường.
- Không cho phép thêm trùng bệnh nhân vào cùng hàng chờ.

**Gọi bệnh nhân tiếp theo**
- Nếu hàng cấp cứu không rỗng, phục vụ bệnh nhân có độ ưu tiên cao nhất.
- Nếu hàng cấp cứu rỗng, lấy bệnh nhân đầu tiên trong hàng thường.
- Nếu cả hai hàng đều rỗng, trả về `std::nullopt`.
- Sau khi lấy bệnh nhân khỏi hàng chờ, trả về hồ sơ bệnh nhân tương ứng.

**Xóa bệnh nhân**
- Phải cập nhật các cấu trúc dữ liệu liên quan.
- Không để lại mã bệnh nhân mồ côi trong Trie hoặc hàng chờ.
- Quy tắc xử lý khi bệnh nhân còn lịch hẹn phải được kiểm tra trước khi xóa.

**Đặt lịch hẹn**
- Bệnh nhân phải tồn tại.
- Lịch hẹn phải có khoảng thời gian hợp lệ.
- Không cho phép lịch hẹn bị trùng theo quy tắc của `AppointmentScheduler`.

---

## 6. Persistence – Storage

**Files:** `persistence/storage.h`, `persistence/storage.cpp`

**Nhiệm vụ:** Đọc dữ liệu khi khởi động và lưu dữ liệu khi có yêu cầu lưu.

Interface đề xuất:

```cpp
class Storage {
public:
    std::vector<Patient> loadPatients() const;

    std::vector<Appointment> loadAppointments() const;

    bool savePatients(
        const std::vector<Patient>& patients
    ) const;

    bool saveAppointments(
        const std::vector<Appointment>& appointments
    ) const;
};
```

Quy ước:
- Dữ liệu sử dụng CSV hoặc JSON.
- Persistence chỉ chịu trách nhiệm đọc và ghi dữ liệu.
- Không thực hiện tìm kiếm, sắp xếp hoặc truy vấn nghiệp vụ thay cho DSA Core.
- Không sử dụng SQL `WHERE`, `ORDER BY` hoặc index của cơ sở dữ liệu để thay thế cấu trúc dữ liệu tự cài đặt.
- Lỗi đọc file hoặc dữ liệu sai định dạng phải được thông báo rõ ràng; không âm thầm bỏ qua dữ liệu lỗi.
- Thống nhất định dạng lưu `Timestamp` dưới dạng ISO 8601, có thông tin múi giờ, và chuyển đổi nhất quán khi đọc/ghi.

---

## 7. Presentation – CLI

**Files:** `presentation/cli.h`, `presentation/cli.cpp`

**Nhiệm vụ:** Hiển thị menu, nhận dữ liệu từ người dùng và gọi các hàm của `ClinicEngine`.

Interface đề xuất:

```cpp
class CLI {
public:
    void run();

private:
    void displayMenu();

    void handleRegisterPatient();

    void handleFindPatient();

    void handleAddEmergencyPatient();

    void handleAddRegularPatient();

    void handleCallNextPatient();

    void handleSearchPrefix();

    void handleBookAppointment();

    void handleCancelAppointment();
};
```

Quy ước:
- CLI không tự triển khai HashTable, Heap, Trie hoặc thuật toán kiểm tra lịch hẹn.
- CLI không truy cập trực tiếp dữ liệu bên trong DSA Core.
- CLI chịu trách nhiệm kiểm tra dữ liệu nhập cơ bản và hiển thị kết quả.
- Mọi xử lý nghiệp vụ phải được gọi thông qua `ClinicEngine`.

---

## 8. Quy tắc giao tiếp giữa các module

Luồng xử lý:

```text
Presentation (CLI)
       |
       v
ClinicEngine
       |
       +---- HashTable
       |
       +---- BinaryHeap
       |
       +---- IndexedHeap
       |
       +---- Trie
       |
       +---- AppointmentScheduler
       |
       v
Persistence (Storage)
```

Quy định:
1. Presentation chỉ giao tiếp nghiệp vụ thông qua ClinicEngine.
2. ClinicEngine điều phối và đồng bộ các cấu trúc dữ liệu.
3. Các cấu trúc dữ liệu không phụ thuộc vào CLI.
4. Persistence không thay thế chức năng xử lý của DSA Core.
5. Models là định nghĩa dữ liệu dùng chung.
6. Các module không tự tạo phiên bản struct riêng nếu đã có trong `models.h`.

---

## 9. Quy tắc Git và phối hợp nhóm

- Mỗi thành viên phải đọc Interface Contract trước khi triển khai module.
- Không sửa interface của module do thành viên khác phụ trách nếu chưa trao đổi.
- Nếu cần thay đổi interface, phải thông báo lý do và thống nhất với nhóm.
- Mọi thay đổi phải được cập nhật vào `INTERFACE_CONTRACT.md`.
- Không commit code chưa biên dịch hoặc chưa kiểm tra cơ bản.
- Tên hàm trong `.cpp` phải khớp hoàn toàn với khai báo trong `.h`.
- Mỗi thành viên phải có đóng góp kỹ thuật và commit thể hiện được phần việc của mình.

## 10. Checklist trước khi tích hợp

- [ ] Tất cả thành viên sử dụng chung `models.h`.
- [ ] Tên class và tên hàm thống nhất.
- [ ] Kiểu tham số và kiểu trả về thống nhất.
- [ ] HashTable tra cứu theo `patientId`.
- [ ] BinaryHeap ưu tiên số nhỏ và FIFO khi bằng điểm.
- [ ] IndexedHeap hỗ trợ FIFO và xóa theo mã bệnh nhân.
- [ ] Trie hỗ trợ tìm kiếm tiền tố.
- [ ] AppointmentScheduler kiểm tra khoảng thời gian bị trùng.
- [ ] ClinicEngine điều phối toàn bộ nghiệp vụ.
- [ ] Persistence chỉ đọc và ghi dữ liệu.
- [ ] Presentation không truy cập trực tiếp cấu trúc dữ liệu.
- [ ] Project biên dịch thành công với C++17.

---

**End of Interface Contract – Version 1.0**
