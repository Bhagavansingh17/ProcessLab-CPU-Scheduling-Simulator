#include "RoundRobin.h"

#include <algorithm>
#include <cstddef>
#include <queue>
#include <stdexcept>

namespace processlab {

RoundRobin::RoundRobin(int timeQuantum) : timeQuantum_(timeQuantum) {
    if (timeQuantum_ <= 0) {
        throw std::invalid_argument("Time quantum must be greater than zero.");
    }
}

int RoundRobin::getTimeQuantum() const noexcept {
    return timeQuantum_;
}

void RoundRobin::setTimeQuantum(int timeQuantum) {
    if (timeQuantum <= 0) {
        throw std::invalid_argument("Time quantum must be greater than zero.");
    }
    timeQuantum_ = timeQuantum;
}

std::string RoundRobin::getName() const {
    return "Round Robin (RR, Q=" + std::to_string(timeQuantum_) + ")";
}

std::string RoundRobin::getShortName() const {
    return "RR(Q=" + std::to_string(timeQuantum_) + ")";
}

bool RoundRobin::isPreemptive() const noexcept {
    return true;
}

SimulationResult RoundRobin::schedule(const std::vector<Process>& processes) const {
    SimulationResult result = makeEmptyResult();
    result.timeQuantum = timeQuantum_;
    if (processes.empty()) {
        return result;
    }

    std::vector<Process> work = prepareProcesses(processes);
    std::queue<std::size_t> readyQueue;

    int currentTime = 0;
    std::size_t nextArrival = 0;
    std::size_t completed = 0;
    const std::size_t total = work.size();

    auto enqueueArrivals = [&]() {
        while (nextArrival < total && work[nextArrival].getArrivalTime() <= currentTime) {
            work[nextArrival].setState(ProcessState::READY);
            readyQueue.push(nextArrival);
            ++nextArrival;
        }
    };

    enqueueArrivals();

    while (completed < total) {
        if (readyQueue.empty()) {
            const int idleUntil = work[nextArrival].getArrivalTime();
            appendSegment(result.timeline, -1, "IDLE", currentTime, idleUntil, true);
            currentTime = idleUntil;
            enqueueArrivals();
            continue;
        }

        const std::size_t idx = readyQueue.front();
        readyQueue.pop();

        Process& proc = work[idx];
        const int startTime = currentTime;
        const int execDuration = std::min(timeQuantum_, proc.getRemainingTime());

        proc.executeFor(execDuration, startTime);
        currentTime += execDuration;

        // Standard OS rule: enqueue newly arrived processes before requeueing
        // the process whose quantum just expired.
        enqueueArrivals();

        bool preempted = false;
        if (proc.isCompleted()) {
            ++completed;
        } else {
            proc.setState(ProcessState::READY);
            // Mark preempted only when another process is waiting to take the CPU next.
            preempted = !readyQueue.empty();
            readyQueue.push(idx);
        }

        appendSegment(result.timeline,
                      proc.getId(),
                      proc.getName(),
                      startTime,
                      currentTime,
                      false,
                      preempted);
    }

    result.processes = std::move(work);
    return result;
}

} // namespace processlab
