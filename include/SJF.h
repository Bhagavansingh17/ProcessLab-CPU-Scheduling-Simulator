#ifndef PROCESSLAB_SJF_H
#define PROCESSLAB_SJF_H

#include "SchedulingAlgorithm.h"

namespace processlab {

/**
 * @brief Shortest Job First (non-preemptive) CPU scheduling algorithm.
 *
 * Selects the available ready process with the smallest burst time.
 * Ties are broken deterministically by arrival time, then process ID.
 */
class SJF : public SchedulingAlgorithm {
public:
    SimulationResult schedule(const std::vector<Process>& processes) const override;
    std::string getName() const override;
    std::string getShortName() const override;
    bool isPreemptive() const noexcept override;
};

} // namespace processlab

#endif // PROCESSLAB_SJF_H
