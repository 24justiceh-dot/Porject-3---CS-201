#ifndef PATIENT_H
#define PATIENT_H

#include <string>

class Doctor;

enum class PatientStatus { Waiting, BeingSeen, Discharged };

class Patient {
public:
    static constexpr int HEALTHY = 0;
    static constexpr int CRITICAL = 10;

    Patient(const std::string& name, int age, const std::string& dob,
            int condition, int arrivalTime, int timeLimit);

    const std::string& getName() const;
    int getAge() const;
    const std::string& getDob() const;
    int getCondition() const;
    int getArrivalTime() const;
    int getTimeLimit() const;
    int getTreatmentStart() const;
    int getDischargeTime() const;
    PatientStatus getStatus() const;
    Doctor* getAssignedDoctor() const;

    // returns true if condition level is at the critical maximum
    bool isCritical() const;

    // returns true if condition level is at the healthy minimum
    bool isHealthy() const;

    // returns amount of ticks the patient has
    int waitingTime(int now) const;

    // raises the condition by one if waiting patient exceeded time limit
    bool tryWorsen(int now);

    // marks patient as seen by the given doctor
    void startTreatment(Doctor* doctor, int now);

    // marks patient as discharged/healthy
    void discharge(int now);

    // returns status as display text for visualizer.
    std::string statusString() const;

private:
    std::string name_;
    int age_;
    std::string dob_;
    int condition_;
    int arrivalTime_;
    int timeLimit_;
    int lastEscalation_;
    int treatmentStart_;
    int dischargeTime_;
    PatientStatus status_;
    Doctor* assignedDoctor_;
};

// Orders patients for std::priority_queue: higher condition first, then earlier arrival.
struct PatientPriority {
    bool operator()(const Patient* a, const Patient* b) const;
};

#endif
