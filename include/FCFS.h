#ifndef PROCESSLAB_FCFS_H
#define PROCESSLAB_FCFS_H

#include "SchedulingAlgorithm.h"

namespace processlab {

/**
 * @brief First Come First Served (non-preemptive) CPU scheduling algorithm.
 *
 * Dispatches processes strictly in order of arrival time, breaking ties
 * deterministically by smaller process ID.
 */
class FCFS : public SchedulingAlgorithm {
public:
    SimulationResult schedule(const std::vector<Process>& processes) const override;
    std::string getName() const override;
    std::string getShortName() const override;
    bool isPreemptive() const noexcept override;
};

} // namespace processlab

#endif // PROCESSLAB_FCFS_H
