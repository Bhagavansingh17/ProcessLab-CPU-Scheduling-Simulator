#include "Scheduler.h"

#include "FCFS.h"
#include "PriorityScheduling.h"
#include "RoundRobin.h"
#include "SJF.h"
#include "SRTF.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_set>
#include <utility>

namespace processlab {

Scheduler::Scheduler(std::unique_ptr<SchedulingAlgorithm> algorithm)
    : algorithm_(std::move(algorithm)) {}

void Scheduler::setAlgorithm(std::unique_ptr<SchedulingAlgorithm> algorithm) {
    algorithm_ = std::move(algorithm);
}

bool Scheduler::hasAlgorithm() const noexcept {
    return static_cast<bool>(algorithm_);
}

std::string Scheduler::getCurrentAlgorithmName() const {
    return algorithm_ ? algorithm_->getName() : "None";
}

SimulationResult Scheduler::run(const std::vector<Process>& processes) const {
    if (!algorithm_) {
        throw std::logic_error("No scheduling algorithm selected.");
    }

    // Pass an independent copy to guarantee isolation across runs.
    SimulationResult result = algorithm_->schedule(processes);

    std::sort(result.processes.begin(), result.processes.end(),
              [](const Process& a, const Process& b) {
                  return a.getId() < b.getId();
              });

    result.metrics = analyzer_.analyze(result);
    return result;
}

std::vector<SimulationResult> Scheduler::compareAll(const std::vector<Process>& processes,
                                                    int roundRobinQuantum) const {
    if (roundRobinQuantum <= 0) {
        throw std::invalid_argument("Round Robin time quantum must be greater than zero.");
    }

    std::vector<std::unique_ptr<SchedulingAlgorithm>> algorithms;
    algorithms.push_back(std::make_unique<FCFS>());
    algorithms.push_back(std::make_unique<SJF>());
    algorithms.push_back(std::make_unique<SRTF>());
    algorithms.push_back(std::make_unique<RoundRobin>(roundRobinQuantum));
    algorithms.push_back(std::make_unique<PriorityScheduling>());

    std::vector<SimulationResult> results;
    results.reserve(algorithms.size());

    Scheduler runner;
    for (auto& algo : algorithms) {
        runner.setAlgorithm(std::move(algo));
        results.push_back(runner.run(processes));
    }

    return results;
}

const PerformanceAnalyzer& Scheduler::getAnalyzer() const noexcept {
    return analyzer_;
}

const GanttChart& Scheduler::getGanttChart() const noexcept {
    return ganttChart_;
}

std::vector<Process> Scheduler::createSampleWorkload() {
    return {
        Process(1, "P1", 0, 7, 2),
        Process(2, "P2", 2, 4, 1),
        Process(3, "P3", 4, 1, 3),
        Process(4, "P4", 5, 4, 2),
        Process(5, "P5", 6, 6, 4)
    };
}

std::vector<Process> Scheduler::loadWorkloadFromCSV(const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        throw std::runtime_error("Unable to open workload file: " + filePath);
    }

    std::vector<Process> processes;
    std::unordered_set<int> seenIds;
    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        // Trim trailing \r for Windows line endings
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        // Skip header row
        if (lineNumber == 1 && (line.find("id") != std::string::npos ||
                                line.find("ID") != std::string::npos ||
                                line.find("arrival") != std::string::npos)) {
            continue;
        }

        std::stringstream ss(line);
        std::string idStr, name, arrivalStr, burstStr, priorityStr;
        if (!std::getline(ss, idStr, ',') ||
            !std::getline(ss, name, ',') ||
            !std::getline(ss, arrivalStr, ',') ||
            !std::getline(ss, burstStr, ',') ||
            !std::getline(ss, priorityStr, ',')) {
            throw std::runtime_error("Malformed CSV row at line " + std::to_string(lineNumber));
        }

        const int id = std::stoi(idStr);
        const int arrival = std::stoi(arrivalStr);
        const int burst = std::stoi(burstStr);
        const int priority = std::stoi(priorityStr);

        if (!seenIds.insert(id).second) {
            throw std::runtime_error("Duplicate process ID " + std::to_string(id) +
                                     " at line " + std::to_string(lineNumber));
        }

        processes.emplace_back(id, name, arrival, burst, priority);
    }

    return processes;
}

} // namespace processlab
