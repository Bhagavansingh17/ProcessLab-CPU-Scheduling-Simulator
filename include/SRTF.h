#ifndef PROCESSLAB_SRTF_H
#define PROCESSLAB_SRTF_H

#include "SchedulingAlgorithm.h"

namespace processlab {

/**
 * @brief Shortest Remaining Time First (preemptive SJF) CPU scheduling algorithm.
 *
 * Preempts the running process whenever a newly arrived process has a
 * strictly shorter remaining burst time. Ties are broken deterministically
 * by arrival time, then process ID.
 */
class SRTF : public SchedulingAlgorithm {
public:
    SimulationResult schedule(const std::vector<Process>& processes) const override;
    std::string getName() const override;
    std::string getShortName() const override;
    bool isPreemptive() const noexcept override;
};

} // namespace processlab

#endif // PROCESSLAB_SRTF_H
