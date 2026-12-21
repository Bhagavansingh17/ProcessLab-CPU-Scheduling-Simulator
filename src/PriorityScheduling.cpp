#include "PriorityScheduling.h"

#include <cstddef>
#include <queue>

namespace processlab {

namespace {

struct PriorityEntry {
    int priority;     // Smaller numeric value = higher priority
    int arrivalTime;
    int id;
    std::size_t index;
};

struct PriorityComparator {
    bool operator()(const PriorityEntry& a, const PriorityEntry& b) const noexcept {
        if (a.priority != b.priority) {
            return a.priority > b.priority;
        }
        if (a.arrivalTime != b.arrivalTime) {
            return a.arrivalTime > b.arrivalTime;
        }
        return a.id > b.id;
    }
};

} // namespace

std::string PriorityScheduling::getName() const {
    return "Priority Scheduling (Non-Preemptive)";
}

std::string PriorityScheduling::getShortName() const {
    return "Priority";
}

bool PriorityScheduling::isPreemptive() const noexcept {
    return false;
}

SimulationResult PriorityScheduling::schedule(const std::vector<Process>& processes) const {
    SimulationResult result = makeEmptyResult();
    if (processes.empty()) {
        return result;
    }

    std::vector<Process> work = prepareProcesses(processes);
    std::priority_queue<PriorityEntry, std::vector<PriorityEntry>, PriorityComparator> readyQueue;

    int currentTime = 0;
    std::size_t nextArrival = 0;
    std::size_t completed = 0;
    const std::size_t total = work.size();

    while (completed < total) {
        while (nextArrival < total && work[nextArrival].getArrivalTime() <= currentTime) {
            work[nextArrival].setState(ProcessState::READY);
            readyQueue.push(PriorityEntry{
                work[nextArrival].getPriority(),
                work[nextArrival].getArrivalTime(),
                work[nextArrival].getId(),
                nextArrival
            });
            ++nextArrival;
        }

        if (readyQueue.empty()) {
            const int idleUntil = work[nextArrival].getArrivalTime();
            appendSegment(result.timeline, -1, "IDLE", currentTime, idleUntil, true);
            currentTime = idleUntil;
            continue;
        }

        const PriorityEntry selected = readyQueue.top();
        readyQueue.pop();

        Process& proc = work[selected.index];
        const int startTime = currentTime;
        const int duration = proc.getRemainingTime();

        proc.executeFor(duration, startTime);
        currentTime += duration;
        ++completed;

        appendSegment(result.timeline, proc.getId(), proc.getName(), startTime, currentTime, false);
    }

    result.processes = std::move(work);
    return result;
}

} // namespace processlab
