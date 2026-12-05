#include "Doctor.h"

#include <algorithm>
#include <cstdio>

#include "Patient.h"

namespace {
int wrapHour(int hour) {
    int h = hour % Doctor::TICKS_PER_DAY;
    return h < 0 ? h + Doctor::TICKS_PER_DAY : h;
}
}

Doctor::Doctor(const std::string& name, int age, const std::string& dob,
               int skill, int shiftStart, int shiftEnd)
    : name_(name),
      age_(age),
      dob_(dob),
      skill_(std::clamp(skill, MIN_SKILL, MAX_SKILL)),
      shiftStart_(wrapHour(shiftStart)),
      shiftEnd_(wrapHour(shiftEnd)),
      busyUntil_(-1),
      currentPatient_(nullptr) {}

const std::string& Doctor::getName() const { return name_; }
int Doctor::getAge() const { return age_; }
const std::string& Doctor::getDob() const { return dob_; }
int Doctor::getSkill() const { return skill_; }
int Doctor::getShiftStart() const { return shiftStart_; }
int Doctor::getShiftEnd() const { return shiftEnd_; }
int Doctor::getBusyUntil() const { return busyUntil_; }
Patient* Doctor::getCurrentPatient() const { return currentPatient_; }

// Returns true if the time of day at tick now falls inside the doctor's shift.
bool Doctor::isOnShift(int now) const {
    int hour = wrapHour(now);
    if (shiftStart_ < shiftEnd_) {
        return hour >= shiftStart_ && hour < shiftEnd_;
    }
    if (shiftStart_ > shiftEnd_) {
        return hour >= shiftStart_ || hour < shiftEnd_;
    }
    return true;
}

// Returns true if the doctor is currently treating a patient.
bool Doctor::isBusy() const { return currentPatient_ != nullptr; }

// Returns true if the doctor is on shift and has no patient.
bool Doctor::isAvailable(int now) const { return !isBusy() && isOnShift(now); }

// Returns true if the doctor has a patient whose treatment is finished at tick now.
bool Doctor::isDoneAt(int now) const { return isBusy() && busyUntil_ <= now; }

// Returns how many ticks this doctor needs to treat the given patient.
int Doctor::treatTime(const Patient& patient) const {
    int work = patient.getCondition() + 2;
    return std::max(1, (work + skill_ - 1) / skill_);
}

// Starts treating the patient and sets the time the doctor becomes free.
void Doctor::assign(Patient* patient, int now) {
    currentPatient_ = patient;
    busyUntil_ = now + treatTime(*patient);
    patient->startTreatment(this, now);
}

// Discharges the current patient, frees the doctor, and returns that patient.
Patient* Doctor::finishTreatment(int now) {
    Patient* finished = currentPatient_;
    if (finished != nullptr) {
        finished->discharge(now);
    }
    currentPatient_ = nullptr;
    busyUntil_ = -1;
    return finished;
}

// Returns the shift as display text such as "08:00-16:00".
std::string Doctor::shiftString() const {
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%02d:00-%02d:00", shiftStart_, shiftEnd_);
    return buffer;
}