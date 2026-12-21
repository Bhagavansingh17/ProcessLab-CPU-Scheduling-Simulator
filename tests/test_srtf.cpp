#include "SRTF.h"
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

void testSampleWorkloadPreemption() {
    Scheduler scheduler(std::make_unique<SRTF>());
    const auto result = scheduler.run(Scheduler::createSampleWorkload());

    // Timeline:
    // P1[0,2]* (rem 5), P2[2,4]* (rem 2), P3[4,5], P2[5,7], P4[7,11], P1[11,16], P5[16,22]
    check(result.timeline.size() == 7, "SRTF timeline should have 7 segments");
    check(result.timeline[0].processId == 1 && result.timeline[0].startTime == 0 &&
          result.timeline[0].endTime == 2 && result.timeline[0].preempted, "P1 preempted at t=2");
    check(result.timeline[1].processId == 2 && result.timeline[1].startTime == 2 &&
          result.timeline[1].endTime == 4 && result.timeline[1].preempted, "P2 preempted at t=4");
    check(result.timeline[2].processId == 3 && result.timeline[2].startTime == 4 &&
          result.timeline[2].endTime == 5 && !result.timeline[2].preempted, "P3 finishes at t=5");
    check(result.timeline[3].processId == 2 && result.timeline[3].startTime == 5 &&
          result.timeline[3].endTime == 7, "P2 resumes and finishes at t=7");
    check(result.timeline[4].processId == 4 && result.timeline[4].endTime == 11, "P4 [7,11]");
    check(result.timeline[5].processId == 1 && result.timeline[5].endTime == 16, "P1 [11,16]");
    check(result.timeline[6].processId == 5 && result.timeline[6].endTime == 22, "P5 [16,22]");

    check(findById(result.processes, 1).getCompletionTime() == 16, "P1 CT == 16");
    check(findById(result.processes, 2).getCompletionTime() == 7, "P2 CT == 7");
    check(findById(result.processes, 3).getCompletionTime() == 5, "P3 CT == 5");
    check(findById(result.processes, 4).getCompletionTime() == 11, "P4 CT == 11");
    check(findById(result.processes, 5).getCompletionTime() == 22, "P5 CT == 22");

    check(findById(result.processes, 1).getRemainingTime() == 0, "P1 remaining == 0");
    check(findById(result.processes, 2).getResponseTime() == 0, "P2 RT == 0");
    check(findById(result.processes, 4).getResponseTime() == 2, "P4 RT == 2");
    check(findById(result.processes, 5).getResponseTime() == 10, "P5 RT == 10");

    checkNear(result.metrics.averageWaitingTime, 4.4, 1e-6, "SRTF avg WT");
    checkNear(result.metrics.averageTurnaroundTime, 8.8, 1e-6, "SRTF avg TT");
    checkNear(result.metrics.averageResponseTime, 2.4, 1e-6, "SRTF avg RT");
}

void testNoUnnecessaryPreemptionOnTie() {
    Scheduler scheduler(std::make_unique<SRTF>());
    std::vector<Process> workload = {
        Process(1, "P1", 0, 6, 1),
        Process(2, "P2", 2, 4, 1) // At t=2, P1 has remaining 4 == P2 burst 4
    };
    const auto result = scheduler.run(workload);
    // P1 keeps CPU without preemption: P1[0,6], P2[6,10]
    check(result.timeline.size() == 2, "Tie in remaining time should not preempt");
    check(result.timeline[0].processId == 1 && result.timeline[0].endTime == 6, "P1 finishes first");
    check(result.timeline[1].processId == 2 && result.timeline[1].endTime == 10, "P2 runs after P1");
}

void testIdlePeriodAndEmpty() {
    Scheduler scheduler(std::make_unique<SRTF>());
    check(scheduler.run({}).timeline.empty(), "Empty SRTF");

    std::vector<Process> workload = {
        Process(1, "P1", 5, 6, 1),
        Process(2, "P2", 7, 1, 1)
    };
    const auto result = scheduler.run(workload);
    // IDLE[0,5], P1[5,7]*, P2[7,8], P1[8,12]
    check(result.timeline.size() == 4, "SRTF with idle has 4 segments");
    check(result.timeline[0].isIdle && result.timeline[0].endTime == 5, "Idle [0,5]");
    check(result.timeline[1].preempted && result.timeline[1].endTime == 7, "P1 preempted at t=7");
    check(findById(result.processes, 1).getCompletionTime() == 12, "P1 CT == 12");
    check(findById(result.processes, 2).getCompletionTime() == 8, "P2 CT == 8");
}

} // namespace

int main() {
    testSampleWorkloadPreemption();
    testNoUnnecessaryPreemptionOnTie();
    testIdlePeriodAndEmpty();
    std::cout << "All SRTF tests passed.\n";
    return 0;
}
