#include "clinic_engine.h"
namespace clinic {
bool ClinicEngine::addPatient(const Patient&) { /* TODO(Khoa + Nhật): cập nhật hồ sơ và Trie */ return false; }
const Patient* ClinicEngine::findPatient(const std::string& id) const { return patients_.find(id); }
bool ClinicEngine::addRegularVisit(const Visit&) { /* TODO(Khoa + Đạt): hàng chờ YC1 */ return false; }
bool ClinicEngine::addEmergencyVisit(const Visit&) { /* TODO(Khoa): Binary Heap */ return false; }
bool ClinicEngine::callNextVisit(Visit&) { /* TODO(Khoa): cấp cứu trước, nếu rỗng lấy lượt thường */ return false; }
bool ClinicEngine::updateWaitingPriority(const std::string& id,int p) { return regularWaiting_.updatePriority(id,p); }
void ClinicEngine::indexPatientName(const std::string& name) { nameIndex_.insert(name); }
std::vector<std::string> ClinicEngine::autocompletePatientName(const std::string& prefix,std::size_t limit) const { return nameIndex_.autocomplete(prefix,limit); }
bool ClinicEngine::hasAppointmentConflict(const Appointment& a,const std::vector<Appointment>& e) const { return appointmentScheduler_.hasConflict(a,e); }
}
