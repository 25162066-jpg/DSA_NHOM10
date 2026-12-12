#include "appointment_scheduler.h"
namespace clinic {
bool AppointmentScheduler::hasConflict(const Appointment& candidate,const std::vector<Appointment>& existing) const {
    // TODO(Nghĩa): cùng doctorId && candidate.startMinute < item.endMinute
    // && item.startMinute < candidate.endMinute.
    return false;
}
bool AppointmentScheduler::canSchedule(const Appointment& candidate,const std::vector<Appointment>& existing) const {
    return candidate.startMinute < candidate.endMinute && !hasConflict(candidate,existing);
}
}
