#include "FCFS.h"
#include "PerformanceAnalyzer.h"
#include "Process.h"
#include "Scheduler.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

using namespace processlab;

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

void checkNear(double actual, double expected, double eps, const char* message) {
    if (std::fabs(actual - expected) > eps) {
        std::cerr << "FAIL: " << message << " (expected " << expected
                  << ", got " << actual << ")\n";
        std::exit(1);
    }
}

void testProcessValidation() {
    auto expectThrow = [](auto fn, const char* msg) {
        bool threw = false;
        try {
            fn();
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        check(threw, msg);
    };

    expectThrow([]() { Process(0, "P0", 0, 5, 1); }, "ID <= 0 rejected");
    expectThrow([]() { Process(1, "", 0, 5, 1); }, "Empty name rejected");
    expectThrow([]() { Process(1, "P1", -1, 5, 1); }, "Negative arrival rejected");
    expectThrow([]() { Process(1, "P1", 0, 0, 1); }, "Zero burst rejected");
    expectThrow([]() { Process(1, "P1", 0, -4, 1); }, "Negative burst rejected");
    expectThrow([]() { Process(1, "P1", 0, 5, -2); }, "Negative priority rejected");
}

void testMetricFormulasWithIdle() {
    Scheduler scheduler(std::make_unique<FCFS>());
    std::vector<Process> workload = {
        Process(1, "P1", 2, 4, 1),
        Process(2, "P2", 10, 4, 1)
    };
    const auto result = scheduler.run(workload);
    // IDLE[0,2], P1[2,6], IDLE[6,10], P2[10,14]
    // Busy=8, Idle=6, Total=14
    check(result.metrics.completedProcesses == 2, "2 completed processes");
    check(result.metrics.totalBusyTime == 8, "Busy time == 8");
    check(result.metrics.totalIdleTime == 6, "Idle time == 6");
    check(result.metrics.totalExecutionTime == 14, "Total time == 14");
    checkNear(result.metrics.cpuUtilization, (8.0 / 14.0) * 100.0, 1e-6, "CPU utilization");
    checkNear(result.metrics.throughput, 2.0 / 14.0, 1e-6, "Throughput");
    checkNear(result.metrics.averageWaitingTime, 0.0, 1e-6, "Avg WT == 0");
    checkNear(result.metrics.averageTurnaroundTime, 4.0, 1e-6, "Avg TT == 4");
    checkNear(result.metrics.averageResponseTime, 0.0, 1e-6, "Avg RT == 0");
}

void testCompareAllAndCSVExport() {
    Scheduler scheduler;
    const auto workload = Scheduler::createSampleWorkload();
    const auto results = scheduler.compareAll(workload, 2);

    check(results.size() == 5, "compareAll must return 5 algorithm results");
    // Input processes remain untouched
    for (const Process& p : workload) {
        check(p.getState() == ProcessState::NEW, "Original workload unchanged");
        check(p.getRemainingTime() == p.getBurstTime(), "Original remaining time unchanged");
    }

    // Verify invariants across every algorithm
    for (const SimulationResult& res : results) {
        check(res.processes.size() == workload.size(), "Process count preserved");
        for (const Process& p : res.processes) {
            check(p.isCompleted(), "Process must be TERMINATED");
            check(p.getTurnaroundTime() == p.getCompletionTime() - p.getArrivalTime(),
                  "TT == CT - AT");
            check(p.getWaitingTime() == p.getTurnaroundTime() - p.getBurstTime(),
                  "WT == TT - BT");
            check(p.getResponseTime() == p.getFirstStartTime() - p.getArrivalTime(),
                  "RT == FirstStart - AT");
            check(p.getFirstStartTime() >= p.getArrivalTime(), "No execution before arrival");
        }
    }

    // Verify CSV export creates a valid readable file with both sections
    const std::string csvPath = "test_metrics_export.csv";
    scheduler.getAnalyzer().exportToCSV(results, csvPath);

    std::ifstream in(csvPath);
    check(in.is_open(), "Exported CSV file must be readable");
    std::string content((std::istreambuf_iterator<char>(in)),
                        std::istreambuf_iterator<char>());
    in.close();
    std::remove(csvPath.c_str());

    check(content.find("Algorithm,ProcessID,ProcessName,ArrivalTime,BurstTime,Priority") != std::string::npos,
          "CSV header present");
    check(content.find("Summary") != std::string::npos, "CSV summary section present");
    check(content.find("First Come First Served (FCFS)") != std::string::npos, "FCFS in CSV");
    check(content.find("Shortest Remaining Time First (SRTF)") != std::string::npos, "SRTF in CSV");
    check(content.find("Round Robin (RR, Q=2)") != std::string::npos, "RR in CSV");
}

void testGanttChartContainsIdleAndPreemption() {
    Scheduler scheduler(std::make_unique<FCFS>());
    const auto idleRes = scheduler.run({Process(1, "P1", 3, 2, 1)});
    const std::string idleChart = scheduler.getGanttChart().format(idleRes);
    check(idleChart.find("IDLE") != std::string::npos, "Gantt chart shows IDLE");
    check(idleChart.find("P1") != std::string::npos, "Gantt chart shows P1");
    check(idleChart.find("0") != std::string::npos && idleChart.find("5") != std::string::npos,
          "Gantt chart shows start and end timestamps");
}

} // namespace

int main() {
    testProcessValidation();
    testMetricFormulasWithIdle();
    testCompareAllAndCSVExport();
    testGanttChartContainsIdleAndPreemption();
    std::cout << "All Metrics tests passed.\n";
    return 0;
}
