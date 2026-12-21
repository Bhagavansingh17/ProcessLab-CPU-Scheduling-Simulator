#include "FCFS.h"

namespace processlab {

std::string FCFS::getName() const {
    return "First Come First Served (FCFS)";
}

std::string FCFS::getShortName() const {
    return "FCFS";
}

bool FCFS::isPreemptive() const noexcept {
    return false;
}

SimulationResult FCFS::schedule(const std::vector<Process>& processes) const {
    SimulationResult result = makeEmptyResult();
    if (processes.empty()) {
        return result;
    }

    // Independent copy sorted by (arrivalTime, id)
    std::vector<Process> work = prepareProcesses(processes);
    int currentTime = 0;

    for (Process& proc : work) {
        if (currentTime < proc.getArrivalTime()) {
            appendSegment(result.timeline, -1, "IDLE", currentTime, proc.getArrivalTime(), true);
            currentTime = proc.getArrivalTime();
        }

        proc.setState(ProcessState::READY);
        const int startTime = currentTime;
        const int duration = proc.getRemainingTime();

        proc.executeFor(duration, startTime);
        currentTime += duration;

        appendSegment(result.timeline, proc.getId(), proc.getName(), startTime, currentTime, false);
    }

    result.processes = std::move(work);
    return result;
}

} // namespace processlab
