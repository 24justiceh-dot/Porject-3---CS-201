#include "Simulation.h"

#include <algorithm>
#include <utility>

Simulation::Simulation(int btreeDegree) : hospital_(btreeDegree) {}

Hospital& Simulation::hospital() { return hospital_; }
const Hospital& Simulation::hospital() const { return hospital_; }

// Adds patients that will arrive at their own arrival times, keeping arrivals sorted by time.
void Simulation::addArrivals(std::vector<std::unique_ptr<Patient>> arrivals) {
    for (auto& patient : arrivals) {
        pending_.push_back(std::move(patient));
    }
    std::stable_sort(pending_.begin(), pending_.end(),
                     [](const std::unique_ptr<Patient>& a, const std::unique_ptr<Patient>& b) {
                         return a->getArrivalTime() < b->getArrivalTime();
                     });
}

// Runs one time tick: arrivals, worsening, finished treatments, then new assignments.
void Simulation::step() {
    log_.clear();
    hospital_.advanceClock();
    spawnArrivals();
    updateConditions();
    completeTreatments();
    assignDoctors();
}

int Simulation::getTime() const { return hospital_.getClock(); }

std::size_t Simulation::pendingArrivals() const { return pending_.size(); }

// Returns true when no arrivals remain and nobody is waiting or being treated.
bool Simulation::isFinished() const {
    if (!pending_.empty() || hospital_.waitingCount() > 0) {
        return false;
    }
    for (const Doctor* doctor : hospital_.allDoctors()) {
        if (doctor->isBusy()) {
            return false;
        }
    }
    return true;
}

// Returns the event messages produced by the most recent step.
const std::vector<std::string>& Simulation::getLog() const { return log_; }

// Admits every pending patient whose arrival time has been reached.
void Simulation::spawnArrivals() {
    int now = hospital_.getClock();
    while (!pending_.empty() && pending_.front()->getArrivalTime() <= now) {
        std::unique_ptr<Patient> patient = std::move(pending_.front());
        pending_.pop_front();
        std::string name = patient->getName();
        int condition = patient->getCondition();
        if (hospital_.admitPatient(std::move(patient))) {
            logEvent(name + " arrived (condition " + std::to_string(condition) + ")");
        } else {
            logEvent("Skipped duplicate patient record for " + name);
        }
    }
}

// Gives waiting patients past their time limit a worse condition, then rebuilds the queue.
void Simulation::updateConditions() {
    int now = hospital_.getClock();
    bool changed = false;
    for (Patient* patient : hospital_.waitingPatients()) {
        if (patient->tryWorsen(now)) {
            changed = true;
            std::string message = patient->getName() + " worsened to condition " +
                                  std::to_string(patient->getCondition());
            if (patient->isCritical()) {
                message += " (CRITICAL)";
            }
            logEvent(message);
        }
    }
    if (changed) {
        hospital_.rebuildWaitingQueue();
    }
}

// Discharges patients whose doctors have finished treating them.
void Simulation::completeTreatments() {
    int now = hospital_.getClock();
    for (Doctor* doctor : hospital_.allDoctors()) {
        if (doctor->isDoneAt(now)) {
            Patient* patient = doctor->finishTreatment(now);
            hospital_.recordDischarge(patient);
            logEvent("Dr. " + doctor->getName() + " discharged " + patient->getName());
        }
    }
}

// Gives each available doctor the highest priority waiting patient.
void Simulation::assignDoctors() {
    int now = hospital_.getClock();
    std::vector<Doctor*> available;
    for (Doctor* doctor : hospital_.allDoctors()) {
        if (doctor->isAvailable(now)) {
            available.push_back(doctor);
        }
    }
    std::stable_sort(available.begin(), available.end(),
                     [](const Doctor* a, const Doctor* b) { return a->getSkill() > b->getSkill(); });

    for (Doctor* doctor : available) {
        Patient* patient = hospital_.popNextPatient();
        if (patient == nullptr) {
            break;
        }
        int condition = patient->getCondition();
        doctor->assign(patient, now);
        logEvent("Dr. " + doctor->getName() + " started " + patient->getName() +
                 " (condition " + std::to_string(condition) + ", " +
                 std::to_string(doctor->getBusyUntil() - now) + " ticks)");
    }
}

// Adds a timestamped message to the current tick's log.
void Simulation::logEvent(const std::string& message) {
    log_.push_back("[t" + std::to_string(hospital_.getClock()) + "] " + message);
}