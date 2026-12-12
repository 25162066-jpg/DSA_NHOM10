#pragma once
#include "appointment_scheduler.h"
#include "binary_heap.h"
#include "hash_table.h"
#include "indexed_heap.h"
#include "trie.h"
#include <string>
#include <vector>
namespace clinic {
// Khoa: facade điều phối. Presentation chỉ gọi ClinicEngine.
class ClinicEngine {
public:
    bool addPatient(const Patient& patient);
    const Patient* findPatient(const std::string& patientId) const;
    bool addRegularVisit(const Visit& visit);
    bool addEmergencyVisit(const Visit& visit);
    bool callNextVisit(Visit& result);
    bool updateWaitingPriority(const std::string& visitId,int newPriority);
    void indexPatientName(const std::string& fullName);
    std::vector<std::string> autocompletePatientName(const std::string& prefix,std::size_t limit=10) const;
    bool hasAppointmentConflict(const Appointment& candidate,const std::vector<Appointment>& existing) const;
private:
    HashTable patients_;
    BinaryHeap emergencyQueue_;
    IndexedHeap regularWaiting_;
    Trie nameIndex_;
    AppointmentScheduler appointmentScheduler_;
};
}
