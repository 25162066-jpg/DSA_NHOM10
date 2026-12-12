#pragma once
#include "../core/models.h"
#include <string>
#include <vector>
namespace clinic {
// Nhật: chỉ đọc/ghi dữ liệu, không xử lý nghiệp vụ.
class Storage {
public:
    bool loadPatients(const std::string& path,std::vector<Patient>& output) const;
    bool savePatients(const std::string& path,const std::vector<Patient>& data) const;
    bool loadAppointments(const std::string& path,std::vector<Appointment>& output) const;
    bool saveAppointments(const std::string& path,const std::vector<Appointment>& data) const;
};
}
