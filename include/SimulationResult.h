#ifndef PROCESSLAB_SIMULATION_RESULT_H
#define PROCESSLAB_SIMULATION_RESULT_H

#include "Process.h"

#include <string>
#include <vector>

namespace processlab {

/**
 * @brief Represents one contiguous CPU execution (or idle) interval.
 */
struct ExecutionSegment {
    int processId = -1;       // -1 when CPU is idle
    std::string label;        // e.g., "P1" or "IDLE"
    int startTime = 0;
    int endTime = 0;
    bool isIdle = false;
    bool preempted = false;   // True if process was interrupted before finishing

    int duration() const noexcept { return endTime - startTime; }
};

/**
 * @brief Aggregate performance metrics computed from a simulation run.
 */
struct PerformanceMetrics {
    double averageWaitingTime = 0.0;
    double averageTurnaroundTime = 0.0;
    double averageResponseTime = 0.0;
    double cpuUtilization = 0.0;     // Percentage in [0, 100]
    double throughput = 0.0;         // Completed processes per unit time
    int totalExecutionTime = 0;      // Total simulation time (makespan from t=0)
    int totalBusyTime = 0;
    int totalIdleTime = 0;
    int completedProcesses = 0;
    int contextSwitches = 0;         // Number of process-to-process switches
};

/**
 * @brief Complete output produced by running a scheduling algorithm.
 */
struct SimulationResult {
    std::string algorithmName;
    std::string shortName;
    bool isPreemptive = false;
    int timeQuantum = 0;             // Positive only for Round Robin
    std::vector<Process> processes;  // Independent process snapshots after run
    std::vector<ExecutionSegment> timeline;
    PerformanceMetrics metrics;
};

/**
 * @brief Appends a segment to the execution timeline, merging adjacent identical segments.
 */
inline void appendSegment(std::vector<ExecutionSegment>& timeline,
                          int processId,
                          const std::string& label,
                          int startTime,
                          int endTime,
                          bool isIdle,
                          bool preempted = false) {
    if (endTime <= startTime) {
        return;
    }

    if (!timeline.empty()) {
        ExecutionSegment& last = timeline.back();
        if (last.processId == processId && last.isIdle == isIdle &&
            last.endTime == startTime && !last.preempted) {
            last.endTime = endTime;
            last.preempted = preempted;
            return;
        }
    }

    timeline.push_back(ExecutionSegment{processId, label, startTime, endTime, isIdle, preempted});
}

} // namespace processlab

#endif // PROCESSLAB_SIMULATION_RESULT_H
