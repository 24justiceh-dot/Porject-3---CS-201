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
    // creates a simulation using B-Tree minimum degree
    explicit Simulation(int btreeDegree = 3);

    Hospital& hospital();
    const Hospital& hospital() const;

    // adds patients that will arrive at a different times
    // keeping arrivals sorted by time
    void addArrivals(std::vector<std::unique_ptr<Patient>> arrivals);

    // runs one time tick: arrivals, worsening, finished treatments, and new assignments
    void step();

    int getTime() const;
    std::size_t pendingArrivals() const;

    // returns true when no arrivals
    bool isFinished() const;

    // returns the event messages
    const std::vector<std::string>& getLog() const;

private:
    // admits every pending patient whose arrival time has been reached
    void spawnArrivals();

    // gives waiting patients past their time limit
    // rebuilds the queue.
    void updateConditions();

    // discharges patients who are finished being treated
    void completeTreatments();

    // gives available doctors highest priority waiting patient
    void assignDoctors();

    // adds a timestamped message to the current ticks
    void logEvent(const std::string& message);

    Hospital hospital_;
    std::deque<std::unique_ptr<Patient>> pending_;
    std::vector<std::string> log_;
};

#endif
