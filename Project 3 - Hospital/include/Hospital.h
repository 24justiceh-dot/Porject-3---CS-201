#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <cstddef>
#include <memory>
#include <queue>
#include <vector>

#include "BTree.h"
#include "Doctor.h"
#include "Keys.h"
#include "Patient.h"

class Hospital {
public:
    // Creates an empty hospital whose two B-Trees use the given minimum degree.
    explicit Hospital(int btreeDegree = 3);

    Hospital(const Hospital&) = delete;
    Hospital& operator=(const Hospital&) = delete;

    int getClock() const;
    int getBTreeDegree() const;
    int patientTreeHeight() const;
    int doctorTreeHeight() const;

    // advances hospital clock forward
    void advanceClock();

    // Takes ownership of the doctor and indexes it in the doctor B-Tree
    // returns false if the key exists
    bool addDoctor(std::unique_ptr<Doctor> doctor);

    // Takes ownership of the patient, indexes it in the patient B-Tree, and queues it
    // returns false if the key exists
    bool admitPatient(std::unique_ptr<Patient> patient);

    // Looks up a patient in the patient B-Tree
    // returns nullptr if not found
    Patient* findPatient(const PatientKey& key) const;

    // Looks up a doctor in the doctor B-Tree
    // returns nullptr if not found.
    Doctor* findDoctor(const DoctorKey& key) const;

    // Returns doctors in sorted key order
    std::vector<Doctor*> allDoctors() const;

    // Returns patients ever admitted in sorted key order
    std::vector<Patient*> allPatients() const;

    // Returns waiting patients from highest to lowest priority
    std::vector<Patient*> waitingPatients() const;

    // Returns how many patients are waiting
    std::size_t waitingCount() const;

    // Removes and returns the highest priority waiting patient
    Patient* popNextPatient();

    // Rebuilds the priority queue so it reflects the changed tick
    void rebuildWaitingQueue();

    // Records patient as discharged so the visualizer can list them
    void recordDischarge(Patient* patient);

    // Returns the patients discharged
    const std::vector<Patient*>& dischargedPatients() const;

private:
    using WaitingQueue = std::priority_queue<Patient*, std::vector<Patient*>, PatientPriority>;

    int clock_;
    int degree_;
    BTree<PatientKey, Patient*> patientTree_;
    BTree<DoctorKey, Doctor*> doctorTree_;
    WaitingQueue waitingQueue_;
    std::vector<std::unique_ptr<Patient>> patientStore_;
    std::vector<std::unique_ptr<Doctor>> doctorStore_;
    std::vector<Patient*> discharged_;
};

#endif
