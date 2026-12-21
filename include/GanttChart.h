#ifndef PROCESSLAB_GANTT_CHART_H
#define PROCESSLAB_GANTT_CHART_H

#include "SimulationResult.h"

#include <iostream>
#include <string>

namespace processlab {

/**
 * @brief Renders an ASCII Gantt chart from a simulation execution timeline.
 *
 * Displays execution order, start/finish timestamps, CPU idle periods,
 * and preemption events where applicable.
 */
class GanttChart {
public:
    /**
     * @brief Renders the Gantt chart for the provided simulation result to os.
     */
    void render(const SimulationResult& result, std::ostream& os = std::cout) const;

    /**
     * @brief Convenience method that returns the rendered Gantt chart as a string.
     */
    std::string format(const SimulationResult& result) const;
};

} // namespace processlab

#endif // PROCESSLAB_GANTT_CHART_H
