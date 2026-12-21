#ifndef PROCESSLAB_ROUND_ROBIN_H
#define PROCESSLAB_ROUND_ROBIN_H

#include "SchedulingAlgorithm.h"

namespace processlab {

/**
 * @brief Round Robin (preemptive, time-quantum based) CPU scheduling algorithm.
 *
 * Maintains a FIFO ready queue. Each dispatched process executes for at most
 * timeQuantum units. Newly arrived processes up to the current time are
 * enqueued before requeueing an unfinished running process.
 */
class RoundRobin : public SchedulingAlgorithm {
public:
    explicit RoundRobin(int timeQuantum = 2);

    int getTimeQuantum() const noexcept;
    void setTimeQuantum(int timeQuantum);

    SimulationResult schedule(const std::vector<Process>& processes) const override;
    std::string getName() const override;
    std::string getShortName() const override;
    bool isPreemptive() const noexcept override;

private:
    int timeQuantum_;
};

} // namespace processlab

#endif // PROCESSLAB_ROUND_ROBIN_H
