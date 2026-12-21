#include "SJF.h"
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
    Scheduler scheduler(std::make_unique<SJF>());
    const auto result = scheduler.run(Scheduler::createSampleWorkload());

    // t=0: P1[0,7] (only available)
    // t=7: ready = P2(4), P3(1), P4(4), P5(6) -> P3[7,8]
    // t=8: ready = P2(4), P4(4), P5(6) -> P2[8,12] (tie: earlier arrival)
    // t=12: P4[12,16]
    // t=16: P5[16,22]
    check(result.timeline.size() == 5, "SJF timeline size == 5");
    check(result.timeline[0].processId == 1, "SJF 1st: P1");
    check(result.timeline[1].processId == 3, "SJF 2nd: P3");
    check(result.timeline[2].processId == 2, "SJF 3rd: P2");
    check(result.timeline[3].processId == 4, "SJF 4th: P4");
    check(result.timeline[4].processId == 5, "SJF 5th: P5");

    check(findById(result.processes, 1).getWaitingTime() == 0, "P1 WT == 0");
    check(findById(result.processes, 2).getWaitingTime() == 6, "P2 WT == 6");
    check(findById(result.processes, 3).getWaitingTime() == 3, "P3 WT == 3");
    check(findById(result.processes, 4).getWaitingTime() == 7, "P4 WT == 7");
    check(findById(result.processes, 5).getWaitingTime() == 10, "P5 WT == 10");

    checkNear(result.metrics.averageWaitingTime, 5.2, 1e-6, "SJF avg WT");
    checkNear(result.metrics.averageTurnaroundTime, 9.6, 1e-6, "SJF avg TT");
    checkNear(result.metrics.averageResponseTime, 5.2, 1e-6, "SJF avg RT");
}

void testSimultaneousArrivals() {
    Scheduler scheduler(std::make_unique<SJF>());
    std::vector<Process> workload = {
        Process(1, "P1", 0, 8, 1),
        Process(2, "P2", 0, 2, 1),
        Process(3, "P3", 0, 4, 1)
    };
    const auto result = scheduler.run(workload);
    // Order: P2[0,2], P3[2,6], P1[6,14]
    check(result.timeline[0].processId == 2, "SJF shortest first: P2");
    check(result.timeline[1].processId == 3, "SJF next shortest: P3");
    check(result.timeline[2].processId == 1, "SJF longest last: P1");
    checkNear(result.metrics.averageWaitingTime, (0.0 + 2.0 + 6.0) / 3.0, 1e-6, "SJF simultaneous avg WT");
}

void testIdlePeriodAndLateArrival() {
    Scheduler scheduler(std::make_unique<SJF>());
    std::vector<Process> workload = {
        Process(1, "P1", 1, 2, 1),
        Process(2, "P2", 6, 5, 1),
        Process(3, "P3", 6, 1, 1)
    };
    const auto result = scheduler.run(workload);
    // IDLE[0,1], P1[1,3], IDLE[3,6], P3[6,7], P2[7,12]
    check(result.timeline.size() == 5, "SJF idle timeline size == 5");
    check(result.timeline[0].isIdle && result.timeline[0].endTime == 1, "Initial idle [0,1]");
    check(result.timeline[2].isIdle && result.timeline[2].startTime == 3 && result.timeline[2].endTime == 6,
          "Mid idle [3,6]");
    check(result.timeline[3].processId == 3, "At t=6, P3(1) beats P2(5)");
    check(result.timeline[4].processId == 2, "Then P2 runs");
}

void testEmptyWorkload() {
    Scheduler scheduler(std::make_unique<SJF>());
    const auto emptyRes = scheduler.run({});
    check(emptyRes.processes.empty() && emptyRes.timeline.empty(), "Empty SJF");
}

} // namespace

int main() {
    testSampleWorkload();
    testSimultaneousArrivals();
    testIdlePeriodAndLateArrival();
    testEmptyWorkload();
    std::cout << "All SJF tests passed.\n";
    return 0;
}
