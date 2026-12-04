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
    // creates an empty hospital whose two B-Trees use the given minimum degree.
    explicit Hospital(int btreeDegree = 3);

    Hospital(const Hospital&) = delete;
    Hospital& operator=(const Hospital&) = delete;

    int getClock() const;
    int getBTreeDegree() const;
    int patientTreeHeight() const;
    int doctorTreeHeight() const;

    // advances hospital clock forward
    void advanceClock();

    // takes ownership of the doctor and indexes it in the doctor B-Tree
    // returns false if the key exists
    bool addDoctor(std::unique_ptr<Doctor> doctor);

    // takes ownership of the patient, indexes it in the patient B-Tree, and queues it
    // returns false if the key exists
    bool admitPatient(std::unique_ptr<Patient> patient);

    // looks up a patient in the patient B-Tree
    // returns nullptr if not found
    Patient* findPatient(const PatientKey& key) const;

    // looks up a doctor in the doctor B-Tree
    // returns nullptr if not found.
    Doctor* findDoctor(const DoctorKey& key) const;

    // returns doctors in sorted key order
    std::vector<Doctor*> allDoctors() const;

    // returns patients ever admitted in sorted key order
    std::vector<Patient*> allPatients() const;

    // returns waiting patients from highest to lowest priority
    std::vector<Patient*> waitingPatients() const;

    // returns how many patients are waiting
    std::size_t waitingCount() const;

    // removes and returns the highest priority waiting patient
    Patient* popNextPatient();

    // rebuilds the priority queue so it reflects the changed tick
    void rebuildWaitingQueue();

    // records patient as discharged so the visualizer can list them
    void recordDischarge(Patient* patient);

    // returns the patients discharged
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
