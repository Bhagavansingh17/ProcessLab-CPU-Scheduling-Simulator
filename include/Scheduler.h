#ifndef PROCESSLAB_SCHEDULER_H
#define PROCESSLAB_SCHEDULER_H

#include "GanttChart.h"
#include "PerformanceAnalyzer.h"
#include "Process.h"
#include "SchedulingAlgorithm.h"
#include "SimulationResult.h"

#include <memory>
#include <string>
#include <vector>

namespace processlab {

/**
 * @brief Coordinates scheduling algorithm selection, execution, analysis, and reporting.
 *
 * Composes a polymorphic SchedulingAlgorithm strategy with PerformanceAnalyzer
 * and GanttChart while remaining strictly decoupled from CLI input handling.
 */
class Scheduler {
public:
    Scheduler() = default;
    explicit Scheduler(std::unique_ptr<SchedulingAlgorithm> algorithm);

    /**
     * @brief Replaces the active scheduling algorithm.
     */
    void setAlgorithm(std::unique_ptr<SchedulingAlgorithm> algorithm);

    /**
     * @brief Returns true if a scheduling algorithm is currently configured.
     */
    bool hasAlgorithm() const noexcept;

    /**
     * @brief Returns the active algorithm's name, or "None" if unset.
     */
    std::string getCurrentAlgorithmName() const;

    /**
     * @brief Runs the configured scheduling algorithm on an independent copy of processes.
     *
     * @throws std::logic_error if no scheduling algorithm has been set.
     */
    SimulationResult run(const std::vector<Process>& processes) const;

    /**
     * @brief Runs all five scheduling algorithms on independent copies of the same workload.
     */
    std::vector<SimulationResult> compareAll(const std::vector<Process>& processes,
                                             int roundRobinQuantum = 2) const;

    const PerformanceAnalyzer& getAnalyzer() const noexcept;
    const GanttChart& getGanttChart() const noexcept;

    /**
     * @brief Returns the standard five-process sample workload.
     */
    static std::vector<Process> createSampleWorkload();

    /**
     * @brief Loads processes from a CSV file (id,name,arrival_time,burst_time,priority).
     */
    static std::vector<Process> loadWorkloadFromCSV(const std::string& filePath);

private:
    std::unique_ptr<SchedulingAlgorithm> algorithm_;
    PerformanceAnalyzer analyzer_;
    GanttChart ganttChart_;
};

} // namespace processlab

#endif // PROCESSLAB_SCHEDULER_H
