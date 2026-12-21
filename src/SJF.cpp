#include "SJF.h"

#include <cstddef>
#include <queue>

namespace processlab {

namespace {

struct SJFEntry {
    int burstTime;
    int arrivalTime;
    int id;
    std::size_t index;
};

struct SJFComparator {
    bool operator()(const SJFEntry& a, const SJFEntry& b) const noexcept {
        if (a.burstTime != b.burstTime) {
            return a.burstTime > b.burstTime;
        }
        if (a.arrivalTime != b.arrivalTime) {
            return a.arrivalTime > b.arrivalTime;
        }
        return a.id > b.id;
    }
};

} // namespace

std::string SJF::getName() const {
    return "Shortest Job First (SJF)";
}

std::string SJF::getShortName() const {
    return "SJF";
}

bool SJF::isPreemptive() const noexcept {
    return false;
}

SimulationResult SJF::schedule(const std::vector<Process>& processes) const {
    SimulationResult result = makeEmptyResult();
    if (processes.empty()) {
        return result;
    }

    std::vector<Process> work = prepareProcesses(processes);
    std::priority_queue<SJFEntry, std::vector<SJFEntry>, SJFComparator> readyQueue;

    int currentTime = 0;
    std::size_t nextArrival = 0;
    std::size_t completed = 0;
    const std::size_t total = work.size();

    while (completed < total) {
        while (nextArrival < total && work[nextArrival].getArrivalTime() <= currentTime) {
            work[nextArrival].setState(ProcessState::READY);
            readyQueue.push(SJFEntry{
                work[nextArrival].getBurstTime(),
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

        const SJFEntry selected = readyQueue.top();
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
