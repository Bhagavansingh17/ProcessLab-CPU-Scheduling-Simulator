#include "FCFS.h"
#include "PriorityScheduling.h"
#include "RoundRobin.h"
#include "SJF.h"
#include "SRTF.h"
#include "Scheduler.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

using namespace processlab;

std::string trim(const std::string& input) {
    std::size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    std::size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

bool readLine(std::string& out) {
    if (!std::getline(std::cin, out)) {
        return false;
    }
    out = trim(out);
    return true;
}

bool parseStrictInt(const std::string& s, int& outValue) {
    if (s.empty()) {
        return false;
    }
    try {
        std::size_t pos = 0;
        const long long val = std::stoll(s, &pos);
        if (pos != s.size() ||
            val < std::numeric_limits<int>::min() ||
            val > std::numeric_limits<int>::max()) {
            return false;
        }
        outValue = static_cast<int>(val);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool promptInt(const std::string& prompt, int minValue, int& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!readLine(line)) {
            return false;
        }
        int parsed = 0;
        if (!parseStrictInt(line, parsed) || parsed < minValue) {
            std::cout << "[Error] Please enter a valid integer >= " << minValue << ".\n";
            continue;
        }
        outValue = parsed;
        return true;
    }
}

bool promptNonEmptyString(const std::string& prompt, std::string& outValue) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!readLine(line)) {
            return false;
        }
        if (line.empty()) {
            std::cout << "[Error] Value cannot be empty.\n";
            continue;
        }
        outValue = line;
        return true;
    }
}

void printMenu() {
    std::cout << "\n=====================================\n"
              << "             PROCESSLAB\n"
              << "       CPU SCHEDULING SIMULATOR\n"
              << "=====================================\n\n"
              << "1. Add Process\n"
              << "2. Load Sample Workload\n"
              << "3. Display Processes\n"
              << "4. Run FCFS Scheduling\n"
              << "5. Run SJF Scheduling\n"
              << "6. Run SRTF Scheduling\n"
              << "7. Run Round Robin Scheduling\n"
              << "8. Run Priority Scheduling\n"
              << "9. Compare All Algorithms\n"
              << "10. Display Process Statistics\n"
              << "11. Display Gantt Chart\n"
              << "12. Export Simulation Report\n"
              << "0. Exit\n\n"
              << "=====================================\n";
}

void displayProcessList(const std::vector<Process>& processes) {
    if (processes.empty()) {
        std::cout << "\n[Info] Process list is empty. Add processes or load the sample workload first.\n";
        return;
    }

    std::cout << "\n--- Current Workload (" << processes.size() << " processes) ---\n";
    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(10) << "Name"
              << std::right
              << std::setw(8) << "Arrival"
              << std::setw(8) << "Burst"
              << std::setw(10) << "Priority"
              << "  " << std::left << std::setw(11) << "State"
              << '\n';
    std::cout << std::string(55, '-') << '\n';
    for (const Process& proc : processes) {
        proc.display(std::cout);
    }
    std::cout << std::string(55, '-') << '\n';
    std::cout << "(Lower numeric priority value = higher priority)\n";
}

bool ensureWorkloadNotEmpty(const std::vector<Process>& processes) {
    if (processes.empty()) {
        std::cout << "\n[Error] No processes in workload. Use option 1 or 2 first.\n";
        return false;
    }
    return true;
}

void runSingleAlgorithm(Scheduler& scheduler,
                        std::unique_ptr<SchedulingAlgorithm> algorithm,
                        const std::vector<Process>& processes,
                        SimulationResult& lastResult,
                        bool& hasLastResult,
                        std::vector<SimulationResult>& lastComparison) {
    scheduler.setAlgorithm(std::move(algorithm));
    SimulationResult result = scheduler.run(processes);

    scheduler.getGanttChart().render(result, std::cout);
    scheduler.getAnalyzer().displayProcessTable(result, std::cout);
    scheduler.getAnalyzer().displaySummary(result, std::cout);

    lastResult = std::move(result);
    hasLastResult = true;
    lastComparison.clear();
}

} // namespace

int main() {
    std::vector<Process> processes;
    std::unordered_set<int> usedIds;
    Scheduler scheduler;
    SimulationResult lastResult;
    bool hasLastResult = false;
    std::vector<SimulationResult> lastComparison;

    bool running = true;
    while (running) {
        printMenu();
        std::cout << "Enter choice: ";
        std::string choiceLine;
        if (!readLine(choiceLine)) {
            std::cout << "\nExiting ProcessLab.\n";
            break;
        }

        int choice = 0;
        if (!parseStrictInt(choiceLine, choice)) {
            std::cout << "[Error] Invalid menu selection. Please enter a number from 0 to 12.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    int id = 0;
                    int arrival = 0;
                    int burst = 0;
                    int priority = 0;
                    std::string name;

                    if (!promptInt("Enter Process ID (> 0): ", 1, id)) {
                        running = false;
                        break;
                    }
                    if (usedIds.count(id) > 0) {
                        std::cout << "[Error] Process ID " << id << " already exists.\n";
                        break;
                    }
                    if (!promptNonEmptyString("Enter Process Name (e.g., P1): ", name) ||
                        !promptInt("Enter Arrival Time (>= 0): ", 0, arrival) ||
                        !promptInt("Enter Burst Time (> 0): ", 1, burst) ||
                        !promptInt("Enter Priority (>= 0, smaller = higher priority): ", 0, priority)) {
                        running = false;
                        break;
                    }

                    processes.emplace_back(id, name, arrival, burst, priority);
                    usedIds.insert(id);
                    std::cout << "[OK] Added process " << name << " (ID=" << id
                              << ", AT=" << arrival << ", BT=" << burst
                              << ", Priority=" << priority << ").\n";
                    break;
                }

                case 2: {
                    processes = Scheduler::createSampleWorkload();
                    usedIds.clear();
                    for (const Process& proc : processes) {
                        usedIds.insert(proc.getId());
                    }
                    hasLastResult = false;
                    lastComparison.clear();
                    std::cout << "[OK] Loaded standard sample workload ("
                              << processes.size() << " processes).\n";
                    displayProcessList(processes);
                    break;
                }

                case 3:
                    displayProcessList(processes);
                    break;

                case 4:
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    runSingleAlgorithm(scheduler, std::make_unique<FCFS>(),
                                       processes, lastResult, hasLastResult, lastComparison);
                    break;

                case 5:
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    runSingleAlgorithm(scheduler, std::make_unique<SJF>(),
                                       processes, lastResult, hasLastResult, lastComparison);
                    break;

                case 6:
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    runSingleAlgorithm(scheduler, std::make_unique<SRTF>(),
                                       processes, lastResult, hasLastResult, lastComparison);
                    break;

                case 7: {
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    int quantum = 0;
                    if (!promptInt("Enter Round Robin Time Quantum (> 0): ", 1, quantum)) {
                        running = false;
                        break;
                    }
                    runSingleAlgorithm(scheduler, std::make_unique<RoundRobin>(quantum),
                                       processes, lastResult, hasLastResult, lastComparison);
                    break;
                }

                case 8:
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    runSingleAlgorithm(scheduler, std::make_unique<PriorityScheduling>(),
                                       processes, lastResult, hasLastResult, lastComparison);
                    break;

                case 9: {
                    if (!ensureWorkloadNotEmpty(processes)) break;
                    int quantum = 2;
                    if (!promptInt("Enter Round Robin Time Quantum for comparison (> 0): ", 1, quantum)) {
                        running = false;
                        break;
                    }
                    lastComparison = scheduler.compareAll(processes, quantum);
                    hasLastResult = false;
                    scheduler.getAnalyzer().displayComparison(lastComparison, std::cout);
                    break;
                }

                case 10: {
                    if (hasLastResult) {
                        scheduler.getAnalyzer().displayProcessTable(lastResult, std::cout);
                        scheduler.getAnalyzer().displaySummary(lastResult, std::cout);
                    } else if (!lastComparison.empty()) {
                        for (const SimulationResult& res : lastComparison) {
                            scheduler.getAnalyzer().displayProcessTable(res, std::cout);
                            scheduler.getAnalyzer().displaySummary(res, std::cout);
                        }
                    } else {
                        std::cout << "[Error] No simulation has been run yet. Run an algorithm (4-9) first.\n";
                    }
                    break;
                }

                case 11: {
                    if (hasLastResult) {
                        scheduler.getGanttChart().render(lastResult, std::cout);
                    } else if (!lastComparison.empty()) {
                        for (const SimulationResult& res : lastComparison) {
                            scheduler.getGanttChart().render(res, std::cout);
                        }
                    } else {
                        std::cout << "[Error] No simulation has been run yet. Run an algorithm (4-9) first.\n";
                    }
                    break;
                }

                case 12: {
                    if (!hasLastResult && lastComparison.empty()) {
                        std::cout << "[Error] No simulation results available to export. Run an algorithm (4-9) first.\n";
                        break;
                    }
                    std::cout << "Enter CSV output path [default: reports/processlab_report.csv]: ";
                    std::string path;
                    if (!readLine(path)) {
                        running = false;
                        break;
                    }
                    if (path.empty()) {
                        path = "reports/processlab_report.csv";
                    }

                    if (hasLastResult) {
                        scheduler.getAnalyzer().exportToCSV(lastResult, path);
                    } else {
                        scheduler.getAnalyzer().exportToCSV(lastComparison, path);
                    }
                    std::cout << "[OK] Simulation report exported to: " << path << '\n';
                    break;
                }

                case 0:
                    std::cout << "Thank you for using ProcessLab. Goodbye!\n";
                    running = false;
                    break;

                default:
                    std::cout << "[Error] Invalid option (" << choice
                              << "). Please choose between 0 and 12.\n";
                    break;
            }
        } catch (const std::exception& ex) {
            std::cout << "[Error] " << ex.what() << '\n';
        }
    }

    return 0;
}
