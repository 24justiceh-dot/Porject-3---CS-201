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
    // reads doctors from a CSV (name,age,dob,skill,shift_start,shift_end)
    // returns how many were added
    static std::size_t loadDoctors(const std::string& path, Hospital& hospital);

    // reads patients from a CSV (name,age,dob,condition,arrival_time,time_limit)
    // returns them sorted by arrival time
    static std::vector<std::unique_ptr<Patient>> loadPatients(const std::string& path);

private:
    // splits one CSV line into trimmed fields
    static std::vector<std::string> splitLine(const std::string& line);

    // returns true for blank lines and lines starting with '#'.
    static bool isSkippable(const std::string& line);
};

#endif
