#include "RoundRobin.h"
#include "Scheduler.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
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

void testSampleWorkloadQuantum2() {
    Scheduler scheduler(std::make_unique<RoundRobin>(2));
    const auto result = scheduler.run(Scheduler::createSampleWorkload());

    // Trace (new arrivals enqueued before requeueing expired process):
    // t=0: Q=[P1]. Run P1[0,2] rem=5. Arr: P2(2). Q=[P2, P1]
    // t=2: Run P2[2,4] rem=2. Arr: P3(4). Q=[P1, P3, P2]
    // t=4: Run P1[4,6] rem=3. Arr: P4(5), P5(6). Q=[P3, P2, P4, P5, P1]
    // t=6: Run P3[6,7] DONE (CT=7). Q=[P2, P4, P5, P1]
    // t=7: Run P2[7,9] DONE (CT=9). Q=[P4, P5, P1]
    // t=9: Run P4[9,11] rem=2. Q=[P5, P1, P4]
    // t=11: Run P5[11,13] rem=4. Q=[P1, P4, P5]
    // t=13: Run P1[13,15] rem=1. Q=[P4, P5, P1]
    // t=15: Run P4[15,17] DONE (CT=17). Q=[P5, P1]
    // t=17: Run P5[17,19] rem=2. Q=[P1, P5]
    // t=19: Run P1[19,20] DONE (CT=20). Q=[P5]
    // t=20: Run P5[20,22] DONE (CT=22). Q=[]
    check(findById(result.processes, 1).getCompletionTime() == 20, "P1 CT == 20");
    check(findById(result.processes, 2).getCompletionTime() == 9, "P2 CT == 9");
    check(findById(result.processes, 3).getCompletionTime() == 7, "P3 CT == 7");
    check(findById(result.processes, 4).getCompletionTime() == 17, "P4 CT == 17");
    check(findById(result.processes, 5).getCompletionTime() == 22, "P5 CT == 22");

    check(findById(result.processes, 1).getResponseTime() == 0, "P1 RT == 0");
    check(findById(result.processes, 2).getResponseTime() == 0, "P2 RT == 0");
    check(findById(result.processes, 3).getResponseTime() == 2, "P3 RT == 2");
    check(findById(result.processes, 4).getResponseTime() == 4, "P4 RT == 4");
    check(findById(result.processes, 5).getResponseTime() == 5, "P5 RT == 5");

    // TT: P1=20, P2=7, P3=3, P4=12, P5=16 -> sum=58, avg=11.6
    // WT: P1=13, P2=3, P3=2, P4=8, P5=10 -> sum=36, avg=7.2
    checkNear(result.metrics.averageWaitingTime, 7.2, 1e-6, "RR(Q=2) avg WT");
    checkNear(result.metrics.averageTurnaroundTime, 11.6, 1e-6, "RR(Q=2) avg TT");
    checkNear(result.metrics.averageResponseTime, 2.2, 1e-6, "RR(Q=2) avg RT");
}

void testSampleWorkloadQuantum4() {
    Scheduler scheduler(std::make_unique<RoundRobin>(4));
    const auto result = scheduler.run(Scheduler::createSampleWorkload());

    // t=0: P1[0,4] rem=3. Arr: P2(2), P3(4). Q=[P2, P3, P1]
    // t=4: P2[4,8] DONE (CT=8). Arr: P4(5), P5(6). Q=[P3, P1, P4, P5]
    // t=8: P3[8,9] DONE (CT=9). Q=[P1, P4, P5]
    // t=9: P1[9,12] DONE (CT=12). Q=[P4, P5]
    // t=12: P4[12,16] DONE (CT=16). Q=[P5]
    // t=16: P5[16,20] rem=2 -> Q=[P5] -> P5[20,22] DONE (merged P5[16,22])
    check(findById(result.processes, 1).getCompletionTime() == 12, "Q=4 P1 CT == 12");
    check(findById(result.processes, 2).getCompletionTime() == 8, "Q=4 P2 CT == 8");
    check(findById(result.processes, 3).getCompletionTime() == 9, "Q=4 P3 CT == 9");
    check(findById(result.processes, 4).getCompletionTime() == 16, "Q=4 P4 CT == 16");
    check(findById(result.processes, 5).getCompletionTime() == 22, "Q=4 P5 CT == 22");
    check(result.timeline.back().startTime == 16 && result.timeline.back().endTime == 22,
          "Consecutive solo P5 slices merged cleanly");
}

void testSimultaneousArrivalsAndIdle() {
    Scheduler scheduler(std::make_unique<RoundRobin>(3));
    std::vector<Process> workload = {
        Process(2, "P2", 4, 4, 1),
        Process(1, "P1", 4, 5, 1)
    };
    const auto result = scheduler.run(workload);
    // IDLE[0,4], P1[4,7], P2[7,10], P1[10,12], P2[12,13]
    check(result.timeline.size() == 5, "RR simultaneous with idle: 5 segments");
    check(result.timeline[0].isIdle && result.timeline[0].endTime == 4, "Idle [0,4]");
    check(findById(result.processes, 1).getCompletionTime() == 12, "P1 CT == 12");
    check(findById(result.processes, 2).getCompletionTime() == 13, "P2 CT == 13");
}

void testInvalidQuantumAndEmpty() {
    bool threw = false;
    try {
        RoundRobin invalid(0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    check(threw, "Zero quantum must throw std::invalid_argument");

    threw = false;
    try {
        RoundRobin invalid(-3);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    check(threw, "Negative quantum must throw std::invalid_argument");

    Scheduler scheduler(std::make_unique<RoundRobin>(2));
    check(scheduler.run({}).timeline.empty(), "Empty RR workload");
}

} // namespace

int main() {
    testSampleWorkloadQuantum2();
    testSampleWorkloadQuantum4();
    testSimultaneousArrivalsAndIdle();
    testInvalidQuantumAndEmpty();
    std::cout << "All Round Robin tests passed.\n";
    return 0;
}
