#pragma once
#include <string>
namespace clinic {
struct Patient {
    std::string patientId;
    std::string fullName;
    std::string insuranceId;
};
struct Visit {
    std::string visitId;
    std::string patientId;
    std::string departmentId;
    int priority = 0;       // Số nhỏ hơn = ưu tiên cao hơn (cần xác nhận).
    long long arrivalOrder = 0;
};
struct Appointment {
    std::string appointmentId;
    std::string patientId;
    std::string doctorId;
    std::string departmentId;
    long long startMinute = 0;
    long long endMinute = 0; // Khoảng nửa mở [startMinute, endMinute).
};
}
