#include "PriorityScheduling.h"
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
    Scheduler scheduler(std::make_unique<PriorityScheduling>());
    const auto result = scheduler.run(Scheduler::createSampleWorkload());

    // t=0: P1[0,7] (only available)
    // t=7: ready = P2(prio 1), P4(prio 2), P3(prio 3), P5(prio 4)
    // Order: P1[0,7], P2[7,11], P4[11,15], P3[15,16], P5[16,22]
    check(result.timeline.size() == 5, "Priority timeline size == 5");
    check(result.timeline[0].processId == 1, "Priority 1st: P1");
    check(result.timeline[1].processId == 2, "Priority 2nd: P2");
    check(result.timeline[2].processId == 4, "Priority 3rd: P4");
    check(result.timeline[3].processId == 3, "Priority 4th: P3");
    check(result.timeline[4].processId == 5, "Priority 5th: P5");

    check(findById(result.processes, 1).getWaitingTime() == 0, "P1 WT == 0");
    check(findById(result.processes, 2).getWaitingTime() == 5, "P2 WT == 5");
    check(findById(result.processes, 3).getWaitingTime() == 11, "P3 WT == 11");
    check(findById(result.processes, 4).getWaitingTime() == 6, "P4 WT == 6");
    check(findById(result.processes, 5).getWaitingTime() == 10, "P5 WT == 10");

    checkNear(result.metrics.averageWaitingTime, 6.4, 1e-6, "Priority avg WT");
    checkNear(result.metrics.averageTurnaroundTime, 10.8, 1e-6, "Priority avg TT");
    checkNear(result.metrics.averageResponseTime, 6.4, 1e-6, "Priority avg RT");
}

void testEqualPriorityTies() {
    Scheduler scheduler(std::make_unique<PriorityScheduling>());
    std::vector<Process> workload = {
        Process(3, "P3", 1, 2, 2),
        Process(1, "P1", 0, 3, 2),
        Process(2, "P2", 1, 4, 2)
    };
    const auto result = scheduler.run(workload);
    // P1[0,3], then at t=3 tie between P2(AT=1,ID=2) and P3(AT=1,ID=3) -> P2 then P3
    check(result.timeline[0].processId == 1, "P1 first");
    check(result.timeline[1].processId == 2, "Equal priority tie broken by ID: P2");
    check(result.timeline[2].processId == 3, "P3 last");
}

void testIdlePeriodAndEmpty() {
    Scheduler scheduler(std::make_unique<PriorityScheduling>());
    check(scheduler.run({}).timeline.empty(), "Empty priority");

    std::vector<Process> workload = {
        Process(1, "P1", 4, 2, 5),
        Process(2, "P2", 4, 3, 0) // Higher priority (0 < 5)
    };
    const auto result = scheduler.run(workload);
    // IDLE[0,4], P2[4,7], P1[7,9]
    check(result.timeline.size() == 3, "Idle + 2 processes");
    check(result.timeline[0].isIdle && result.timeline[0].endTime == 4, "Idle [0,4]");
    check(result.timeline[1].processId == 2, "Priority 0 runs before priority 5");
    check(result.timeline[2].processId == 1, "Priority 5 runs after");
}

} // namespace

int main() {
    testSampleWorkload();
    testEqualPriorityTies();
    testIdlePeriodAndEmpty();
    std::cout << "All Priority Scheduling tests passed.\n";
    return 0;
}
