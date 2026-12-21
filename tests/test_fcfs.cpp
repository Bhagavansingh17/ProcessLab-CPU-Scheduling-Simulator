#include "FCFS.h"
#include "Scheduler.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <vector>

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

const Process& findById(const std::vector<Process>& procs, int id) {
    for (const Process& p : procs) {
        if (p.getId() == id) {
            return p;
        }
    }
    std::cerr << "FAIL: Process ID " << id << " not found.\n";
    std::exit(1);
}

void testSampleWorkload() {
    Scheduler scheduler(std::make_unique<FCFS>());
    const auto input = Scheduler::createSampleWorkload();
    const auto result = scheduler.run(input);

    // Order: P1[0,7], P2[7,11], P3[11,12], P4[12,16], P5[16,22]
    check(result.timeline.size() == 5, "FCFS sample timeline size should be 5");
    check(findById(result.processes, 1).getCompletionTime() == 7, "P1 CT");
    check(findById(result.processes, 2).getCompletionTime() == 11, "P2 CT");
    check(findById(result.processes, 3).getCompletionTime() == 12, "P3 CT");
    check(findById(result.processes, 4).getCompletionTime() == 16, "P4 CT");
    check(findById(result.processes, 5).getCompletionTime() == 22, "P5 CT");

    check(findById(result.processes, 1).getWaitingTime() == 0, "P1 WT");
    check(findById(result.processes, 2).getWaitingTime() == 5, "P2 WT");
    check(findById(result.processes, 3).getWaitingTime() == 7, "P3 WT");
    check(findById(result.processes, 4).getWaitingTime() == 7, "P4 WT");
    check(findById(result.processes, 5).getWaitingTime() == 10, "P5 WT");

    checkNear(result.metrics.averageWaitingTime, 5.8, 1e-6, "FCFS avg WT");
    checkNear(result.metrics.averageTurnaroundTime, 10.2, 1e-6, "FCFS avg TT");
    checkNear(result.metrics.averageResponseTime, 5.8, 1e-6, "FCFS avg RT");
    checkNear(result.metrics.cpuUtilization, 100.0, 1e-6, "FCFS CPU util");

    // Verify original input was not mutated
    check(input[0].getState() == ProcessState::NEW, "Input process must remain unchanged");
    check(input[0].getRemainingTime() == input[0].getBurstTime(), "Input remaining time unchanged");
}

void testCpuIdleAndUnsortedInput() {
    Scheduler scheduler(std::make_unique<FCFS>());
    std::vector<Process> workload = {
        Process(2, "P2", 10, 3, 1),
        Process(1, "P1", 2, 4, 2)
    };
    const auto result = scheduler.run(workload);

    // Timeline: IDLE[0,2], P1[2,6], IDLE[6,10], P2[10,13]
    check(result.timeline.size() == 4, "Idle timeline should have 4 segments");
    check(result.timeline[0].isIdle && result.timeline[0].startTime == 0 && result.timeline[0].endTime == 2,
          "Initial idle period [0,2]");
    check(!result.timeline[1].isIdle && result.timeline[1].processId == 1, "P1 runs first");
    check(result.timeline[2].isIdle && result.timeline[2].startTime == 6 && result.timeline[2].endTime == 10,
          "Middle idle period [6,10]");
    check(!result.timeline[3].isIdle && result.timeline[3].processId == 2, "P2 runs second");

    check(result.metrics.totalIdleTime == 6, "Total idle time == 6");
    check(result.metrics.totalBusyTime == 7, "Total busy time == 7");
    check(result.metrics.totalExecutionTime == 13, "Total execution time == 13");
}

void testSimultaneousArrivals() {
    Scheduler scheduler(std::make_unique<FCFS>());
    std::vector<Process> workload = {
        Process(3, "P3", 0, 2, 1),
        Process(1, "P1", 0, 5, 1),
        Process(2, "P2", 0, 3, 1)
    };
    const auto result = scheduler.run(workload);
    // Deterministic tie-breaking by ID: P1[0,5], P2[5,8], P3[8,10]
    check(result.timeline[0].processId == 1, "Simultaneous tie break P1 first");
    check(result.timeline[1].processId == 2, "Simultaneous tie break P2 second");
    check(result.timeline[2].processId == 3, "Simultaneous tie break P3 third");
    check(findById(result.processes, 3).getCompletionTime() == 10, "P3 CT == 10");
}

void testEmptyAndSingleProcess() {
    Scheduler scheduler(std::make_unique<FCFS>());
    const auto emptyRes = scheduler.run({});
    check(emptyRes.processes.empty() && emptyRes.timeline.empty(), "Empty workload");

    const auto singleRes = scheduler.run({Process(1, "Solo", 3, 5, 1)});
    check(singleRes.timeline.size() == 2, "Single process with initial idle");
    check(findById(singleRes.processes, 1).getCompletionTime() == 8, "Solo CT == 8");
    check(findById(singleRes.processes, 1).getWaitingTime() == 0, "Solo WT == 0");
    check(findById(singleRes.processes, 1).getResponseTime() == 0, "Solo RT == 0");
}

} // namespace

int main() {
    testSampleWorkload();
    testCpuIdleAndUnsortedInput();
    testSimultaneousArrivals();
    testEmptyAndSingleProcess();
    std::cout << "All FCFS tests passed.\n";
    return 0;
}
