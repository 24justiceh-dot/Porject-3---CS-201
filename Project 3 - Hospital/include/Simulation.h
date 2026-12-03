#ifndef SIMULATION_H
#define SIMULATION_H

#include <cstddef>
#include <deque>
#include <memory>
#include <string>
#include <vector>

#include "Hospital.h"
#include "Patient.h"

class Simulation {
public:
    // Creates a simulation that owns a hospital using the given B-Tree minimum degree.
    explicit Simulation(int btreeDegree = 3);

    Hospital& hospital();
    const Hospital& hospital() const;

    // Adds patients that will arrive at their own arrival times, keeping arrivals sorted by time.
    void addArrivals(std::vector<std::unique_ptr<Patient>> arrivals);

    // Runs one time tick: arrivals, worsening, finished treatments, then new assignments.
    void step();

    int getTime() const;
    std::size_t pendingArrivals() const;

    // Returns true when no arrivals remain and nobody is waiting or being treated.
    bool isFinished() const;

    // Returns the event messages produced by the most recent step.
    const std::vector<std::string>& getLog() const;

private:
    // Admits every pending patient whose arrival time has been reached.
    void spawnArrivals();

    // Gives waiting patients past their time limit a worse condition, then rebuilds the queue.
    void updateConditions();

    // Discharges patients whose doctors have finished treating them.
    void completeTreatments();

    // Gives each available doctor the highest priority waiting patient.
    void assignDoctors();

    // Adds a timestamped message to the current tick's log.
    void logEvent(const std::string& message);

    Hospital hospital_;
    std::deque<std::unique_ptr<Patient>> pending_;
    std::vector<std::string> log_;
};

#endif