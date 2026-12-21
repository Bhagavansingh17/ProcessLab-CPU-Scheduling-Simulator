#include "SRTF.h"

#include <algorithm>
#include <cstddef>
#include <queue>

namespace processlab {

namespace {

struct SRTFEntry {
    int remainingTime;
    int arrivalTime;
    int id;
    std::size_t index;
};

struct SRTFComparator {
    bool operator()(const SRTFEntry& a, const SRTFEntry& b) const noexcept {
        if (a.remainingTime != b.remainingTime) {
            return a.remainingTime > b.remainingTime;
        }
        if (a.arrivalTime != b.arrivalTime) {
            return a.arrivalTime > b.arrivalTime;
        }
        return a.id > b.id;
    }
};

} // namespace

std::string SRTF::getName() const {
    return "Shortest Remaining Time First (SRTF)";
}

std::string SRTF::getShortName() const {
    return "SRTF";
}

bool SRTF::isPreemptive() const noexcept {
    return true;
}

SimulationResult SRTF::schedule(const std::vector<Process>& processes) const {
    SimulationResult result = makeEmptyResult();
    if (processes.empty()) {
        return result;
    }

    std::vector<Process> work = prepareProcesses(processes);
    std::priority_queue<SRTFEntry, std::vector<SRTFEntry>, SRTFComparator> readyQueue;

    int currentTime = 0;
    std::size_t nextArrival = 0;
    std::size_t completed = 0;
    const std::size_t total = work.size();
    bool hasActive = false;
    std::size_t activeIndex = 0;

    auto enqueueArrivals = [&]() {
        while (nextArrival < total && work[nextArrival].getArrivalTime() <= currentTime) {
            work[nextArrival].setState(ProcessState::READY);
            readyQueue.push(SRTFEntry{
                work[nextArrival].getRemainingTime(),
                work[nextArrival].getArrivalTime(),
                work[nextArrival].getId(),
                nextArrival
            });
            ++nextArrival;
        }
    };

    while (completed < total) {
        enqueueArrivals();

        if (!hasActive) {
            if (readyQueue.empty()) {
                const int idleUntil = work[nextArrival].getArrivalTime();
                appendSegment(result.timeline, -1, "IDLE", currentTime, idleUntil, true);
                currentTime = idleUntil;
                continue;
            }
            activeIndex = readyQueue.top().index;
            readyQueue.pop();
            hasActive = true;
        } else if (!readyQueue.empty() &&
                   readyQueue.top().remainingTime < work[activeIndex].getRemainingTime()) {
            // Strictly shorter remaining time triggers preemption
            Process& preemptedProc = work[activeIndex];
            preemptedProc.setState(ProcessState::READY);
            if (!result.timeline.empty() && !result.timeline.back().isIdle &&
                result.timeline.back().processId == preemptedProc.getId()) {
                result.timeline.back().preempted = true;
            }
            readyQueue.push(SRTFEntry{
                preemptedProc.getRemainingTime(),
                preemptedProc.getArrivalTime(),
                preemptedProc.getId(),
                activeIndex
            });

            activeIndex = readyQueue.top().index;
            readyQueue.pop();
        }

        Process& currentProc = work[activeIndex];
        const int finishTime = currentTime + currentProc.getRemainingTime();
        const int nextEventTime = (nextArrival < total)
            ? std::min(finishTime, work[nextArrival].getArrivalTime())
            : finishTime;
        const int runDuration = nextEventTime - currentTime;

        currentProc.executeFor(runDuration, currentTime);
        appendSegment(result.timeline,
                      currentProc.getId(),
                      currentProc.getName(),
                      currentTime,
                      nextEventTime,
                      false,
                      false);
        currentTime = nextEventTime;

        if (currentProc.isCompleted()) {
            ++completed;
            hasActive = false;
        }
    }

    result.processes = std::move(work);
    return result;
}

} // namespace processlab
