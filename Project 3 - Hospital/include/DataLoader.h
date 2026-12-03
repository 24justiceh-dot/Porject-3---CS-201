#ifndef DATALOADER_H
#define DATALOADER_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Doctor.h"
#include "Hospital.h"
#include "Patient.h"

class DataLoader {
public:
    // Reads doctors from a CSV (name,age,dob,skill,shift_start,shift_end) into the hospital; returns how many were added.
    static std::size_t loadDoctors(const std::string& path, Hospital& hospital);

    // Reads patients from a CSV (name,age,dob,condition,arrival_time,time_limit) and returns them sorted by arrival time.
    static std::vector<std::unique_ptr<Patient>> loadPatients(const std::string& path);

private:
    // Splits one CSV line into trimmed fields.
    static std::vector<std::string> splitLine(const std::string& line);

    // Returns true for blank lines and lines starting with '#'.
    static bool isSkippable(const std::string& line);
};

#endif