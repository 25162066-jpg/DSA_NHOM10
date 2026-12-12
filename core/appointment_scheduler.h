#pragma once
#include "models.h"
#include <vector>
namespace clinic {
// Nghĩa: lịch của cùng bác sĩ không được chồng lấn.
// Khoảng [start,end): lịch kết thúc đúng lúc lịch khác bắt đầu là hợp lệ.
class AppointmentScheduler {
public:
    bool hasConflict(const Appointment& candidate,const std::vector<Appointment>& existing) const;
    bool canSchedule(const Appointment& candidate,const std::vector<Appointment>& existing) const;
};
}
