#ifndef KEYS_H
#define KEYS_H

#include <string>
#include <tuple>

#include "Doctor.h"
#include "Patient.h"

struct PatientKey {
    std::string name;
    int age;
    std::string dob;

    PatientKey(const std::string& n, int a, const std::string& d) : name(n), age(a), dob(d) {}

    // builds the key from existing patient
    explicit PatientKey(const Patient& p) : name(p.getName()), age(p.getAge()), dob(p.getDob()) {}

    // orders keys by name, age, date of birth
    bool operator<(const PatientKey& other) const {
        return std::tie(name, age, dob) < std::tie(other.name, other.age, other.dob);
    }

    // returns true if all three fields match
    bool operator==(const PatientKey& other) const {
        return std::tie(name, age, dob) == std::tie(other.name, other.age, other.dob);
    }
};

struct DoctorKey {
    std::string name;
    int age;
    std::string dob;

    DoctorKey(const std::string& n, int a, const std::string& d) : name(n), age(a), dob(d) {}

    // builds the key from an existing doctor
    explicit DoctorKey(const Doctor& d) : name(d.getName()), age(d.getAge()), dob(d.getDob()) {}

    // orders keys by name, age, date of birth
    bool operator<(const DoctorKey& other) const {
        return std::tie(name, age, dob) < std::tie(other.name, other.age, other.dob);
    }

    // returns true if all three fields match
    bool operator==(const DoctorKey& other) const {
        return std::tie(name, age, dob) == std::tie(other.name, other.age, other.dob);
    }
};

#endif
