# Clinic DSA Project (C++17)

## Kiến trúc 3 tầng
- `presentation/`: nhập/xuất, chỉ gọi `ClinicEngine`.
- `core/`: cấu trúc dữ liệu và nghiệp vụ; `ClinicEngine` điều phối.
- `persistence/`: đọc/ghi CSV, không xử lý nghiệp vụ.

## Yêu cầu và phân công
| Mã | Yêu cầu | Giải pháp | Thành viên |
|---|---|---|---|
| MC1 | Tra cứu chính xác hồ sơ theo mã | Hash Table | Nhật |
| MC2 | Phục vụ cấp cứu theo mức ưu tiên | Binary Min-Heap | Khoa |
| YC1 | Danh sách chờ theo thứ tự tiếp nhận | Hàng chờ thường + Indexed Heap theo đặc tả đã chốt | Đạt |
| YC2 | Tìm tên theo tiền tố | Trie | Đăng |
| YC3 | Phát hiện lịch hẹn cùng bác sĩ bị chồng lấn | Kiểm tra khoảng `[start,end)` | Nghĩa |

### Cặp xung đột MC2 ↔ YC1
YC1 cần bảo toàn thứ tự đến trước của bệnh nhân thường; MC2 cần ưu tiên cấp cứu theo mức độ khẩn cấp. Giải pháp dự kiến là tách luồng thường FIFO và luồng cấp cứu dùng Binary Heap. Khi gọi lượt tiếp theo, ưu tiên cấp cứu; nếu không có cấp cứu thì lấy người đầu hàng chờ thường. Quy tắc này cần được mô tả và kiểm thử rõ trong báo cáo.

## Build bằng g++
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp core/*.cpp persistence/*.cpp presentation/*.cpp -o clinic
```
PowerShell:
```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp core/*.cpp persistence/*.cpp presentation/*.cpp -o clinic.exe
.\clinic.exe
```
Hoặc dùng CMake:
```bash
cmake -S . -B build
cmake --build build
```

## Git workflow
Mỗi người làm trên branch riêng, commit/push, tạo Pull Request và review trước khi merge vào `main`. Không tự ý đổi interface chung. C++17 là chuẩn thống nhất.

## Lưu ý
Đây là bộ khung khởi tạo, chưa phải chương trình hoàn chỉnh. Các hàm có `TODO` cần được triển khai. Không thay cấu trúc dữ liệu yêu cầu bằng container STL tương đương nếu đề yêu cầu tự cài đặt.
