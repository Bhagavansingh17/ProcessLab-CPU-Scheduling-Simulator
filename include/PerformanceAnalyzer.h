#ifndef PROCESSLAB_PERFORMANCE_ANALYZER_H
#define PROCESSLAB_PERFORMANCE_ANALYZER_H

#include "SimulationResult.h"

#include <iostream>
#include <string>
#include <vector>

namespace processlab {

/**
 * @brief Computes, displays, compares, and exports CPU scheduling performance metrics.
 */
class PerformanceAnalyzer {
public:
    /**
     * @brief Calculates aggregate scheduling metrics from a completed simulation result.
     */
    PerformanceMetrics analyze(const SimulationResult& result) const;

    /**
     * @brief Prints the per-process metric table for a simulation result.
     */
    void displayProcessTable(const SimulationResult& result, std::ostream& os = std::cout) const;

    /**
     * @brief Prints aggregate performance metrics for a simulation result.
     */
    void displaySummary(const SimulationResult& result, std::ostream& os = std::cout) const;

    /**
     * @brief Prints a side-by-side comparison table across multiple algorithms.
     */
    void displayComparison(const std::vector<SimulationResult>& results,
                           std::ostream& os = std::cout) const;

    /**
     * @brief Exports per-process details and summary metrics to an RFC-4180 CSV file.
     *
     * @throws std::runtime_error if the file cannot be opened or written.
     */
    void exportToCSV(const std::vector<SimulationResult>& results,
                     const std::string& filePath) const;

    /**
     * @brief Convenience overload for exporting a single simulation result.
     */
    void exportToCSV(const SimulationResult& result,
                     const std::string& filePath) const;
};

} // namespace processlab

#endif // PROCESSLAB_PERFORMANCE_ANALYZER_H
