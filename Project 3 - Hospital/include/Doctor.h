#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>

class Patient;

class Doctor {
public:
    static constexpr int TICKS_PER_DAY = 24;
    static constexpr int MIN_SKILL = 1;
    static constexpr int MAX_SKILL = 10;

    Doctor(const std::string& name, int age, const std::string& dob,
           int skill, int shiftStart, int shiftEnd);

    const std::string& getName() const;
    int getAge() const;
    const std::string& getDob() const;
    int getSkill() const;
    int getShiftStart() const;
    int getShiftEnd() const;
    int getBusyUntil() const;
    Patient* getCurrentPatient() const;

    // returns true if the time of day at tick now falls inside the doctor's shift
    bool isOnShift(int now) const;

    // returns true if the doctor is currently treating a patient
    bool isBusy() const;

    // returns true if the doctor is on shift and has no patient
    bool isAvailable(int now) const;

    // returns true if the doctor has a patient whose treatment is finished at tick now
    bool isDoneAt(int now) const;

    // returns how many ticks this doctor needs to treat the given patient
    int treatTime(const Patient& patient) const;

    // starts treating the patient and sets the time the doctor becomes free
    void assign(Patient* patient, int now);

    // discharges the current patient, frees the doctor, and returns that patient
    Patient* finishTreatment(int now);

    // returns the shift as display text such as "08:00-16:00"
    std::string shiftString() const;

private:
    std::string name_;
    int age_;
    std::string dob_;
    int skill_;
    int shiftStart_;
    int shiftEnd_;
    int busyUntil_;
    Patient* currentPatient_;
};

#endif
