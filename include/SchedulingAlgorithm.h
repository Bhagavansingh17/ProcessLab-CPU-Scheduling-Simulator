#ifndef PROCESSLAB_SCHEDULING_ALGORITHM_H
#define PROCESSLAB_SCHEDULING_ALGORITHM_H

#include "Process.h"
#include "SimulationResult.h"

#include <algorithm>
#include <string>
#include <vector>

namespace processlab {

/**
 * @brief Abstract base class defining the common interface for CPU scheduling algorithms.
 *
 * Derived classes implement specific scheduling policies while receiving
 * independent copies of the input workload so simulations never mutate
 * caller state or interfere with each other.
 */
class SchedulingAlgorithm {
public:
    virtual ~SchedulingAlgorithm() = default;

    /**
     * @brief Executes the scheduling algorithm on an independent copy of processes.
     */
    virtual SimulationResult schedule(const std::vector<Process>& processes) const = 0;

    /**
     * @brief Returns the full human-readable name of the algorithm.
     */
    virtual std::string getName() const = 0;

    /**
     * @brief Returns a compact identifier for tables and CSV exports.
     */
    virtual std::string getShortName() const = 0;

    /**
     * @brief Indicates whether this scheduling policy supports preemption.
     */
    virtual bool isPreemptive() const noexcept = 0;

protected:
    /**
     * @brief Clones, resets, and deterministically sorts processes by (arrivalTime, id).
     */
    static std::vector<Process> prepareProcesses(const std::vector<Process>& input) {
        std::vector<Process> copy = input;
        for (Process& proc : copy) {
            proc.reset();
        }
        std::sort(copy.begin(), copy.end(), [](const Process& a, const Process& b) {
            if (a.getArrivalTime() != b.getArrivalTime()) {
                return a.getArrivalTime() < b.getArrivalTime();
            }
            return a.getId() < b.getId();
        });
        return copy;
    }

    /**
     * @brief Initializes a SimulationResult populated with algorithm metadata.
     */
    SimulationResult makeEmptyResult() const {
        SimulationResult result;
        result.algorithmName = getName();
        result.shortName = getShortName();
        result.isPreemptive = isPreemptive();
        return result;
    }
};

} // namespace processlab

#endif // PROCESSLAB_SCHEDULING_ALGORITHM_H
