#ifndef PROCESSLAB_PRIORITY_SCHEDULING_H
#define PROCESSLAB_PRIORITY_SCHEDULING_H

#include "SchedulingAlgorithm.h"

namespace processlab {

/**
 * @brief Non-preemptive Priority CPU scheduling algorithm.
 *
 * Smaller numeric priority values indicate higher priority.
 * Ties are broken deterministically by arrival time, then process ID.
 */
class PriorityScheduling : public SchedulingAlgorithm {
public:
    SimulationResult schedule(const std::vector<Process>& processes) const override;
    std::string getName() const override;
    std::string getShortName() const override;
    bool isPreemptive() const noexcept override;
};

} // namespace processlab

#endif // PROCESSLAB_PRIORITY_SCHEDULING_H
