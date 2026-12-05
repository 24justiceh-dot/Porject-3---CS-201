#include "Patient.h"

#include <algorithm>

Patient::Patient(const std::string& name, int age, const std::string& dob,
                 int condition, int arrivalTime, int timeLimit)
    : name_(name),
      age_(age),
      dob_(dob),
      condition_(std::clamp(condition, HEALTHY, CRITICAL)),
      arrivalTime_(arrivalTime),
      timeLimit_(std::max(timeLimit, 1)),
      lastEscalation_(arrivalTime),
      treatmentStart_(-1),
      dischargeTime_(-1),
      status_(PatientStatus::Waiting),
      assignedDoctor_(nullptr) {}

const std::string& Patient::getName() const { return name_; }
int Patient::getAge() const { return age_; }
const std::string& Patient::getDob() const { return dob_; }
int Patient::getCondition() const { return condition_; }
int Patient::getArrivalTime() const { return arrivalTime_; }
int Patient::getTimeLimit() const { return timeLimit_; }
int Patient::getTreatmentStart() const { return treatmentStart_; }
int Patient::getDischargeTime() const { return dischargeTime_; }
PatientStatus Patient::getStatus() const { return status_; }
Doctor* Patient::getAssignedDoctor() const { return assignedDoctor_; }

// Returns true if the condition level is at the critical maximum.
bool Patient::isCritical() const { return condition_ >= CRITICAL; }

// Returns true if the condition level is at the healthy minimum.
bool Patient::isHealthy() const { return condition_ <= HEALTHY; }

// Returns how many ticks the patient has been in the hospital at time now.
int Patient::waitingTime(int now) const { return now - arrivalTime_; }

// Raises the condition by one if a waiting patient exceeded the time limit; returns true if it changed.
bool Patient::tryWorsen(int now) {
    if (status_ != PatientStatus::Waiting || isCritical()) {
        return false;
    }
    if (now - lastEscalation_ < timeLimit_) {
        return false;
    }
    ++condition_;
    lastEscalation_ = now;
    return true;
}

// Marks the patient as being seen by the given doctor.
void Patient::startTreatment(Doctor* doctor, int now) {
    status_ = PatientStatus::BeingSeen;
    assignedDoctor_ = doctor;
    treatmentStart_ = now;
}

// Marks the patient as discharged and fully healthy.
void Patient::discharge(int now) {
    status_ = PatientStatus::Discharged;
    condition_ = HEALTHY;
    dischargeTime_ = now;
    assignedDoctor_ = nullptr;
}

// Returns the status as display text for the visualizer.
std::string Patient::statusString() const {
    switch (status_) {
        case PatientStatus::Waiting: return "Waiting";
        case PatientStatus::BeingSeen: return "Being seen";
        case PatientStatus::Discharged: return "Discharged";
    }
    return "Unknown";
}

// Orders patients for std::priority_queue: higher condition first, then earlier arrival.
bool PatientPriority::operator()(const Patient* a, const Patient* b) const {
    if (a->getCondition() != b->getCondition()) {
        return a->getCondition() < b->getCondition();
    }
    return a->getArrivalTime() > b->getArrivalTime();
}