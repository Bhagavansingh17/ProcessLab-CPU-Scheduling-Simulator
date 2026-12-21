# ProcessLab – CPU Process Scheduling and Performance Analysis Simulator

A modular, zero-dependency **C++17** command-line simulator that models how operating systems schedule CPU-bound processes across five classic scheduling algorithms, renders ASCII Gantt charts with idle and preemption markers, computes performance metrics, compares algorithms side by side, and exports spreadsheet-ready CSV reports.

---

## Table of Contents

1. [Overview](#overview)
2. [Problem Statement](#problem-statement)
3. [Objectives](#objectives)
4. [Features](#features)
5. [Technology Stack](#technology-stack)
6. [Architecture Overview](#architecture-overview)
7. [Class Responsibilities](#class-responsibilities)
8. [OOP Concepts Demonstrated](#oop-concepts-demonstrated)
9. [Scheduling Algorithms](#scheduling-algorithms)
10. [Scheduling Formulas](#scheduling-formulas)
11. [Gantt Chart Format](#gantt-chart-format)
12. [Performance Comparison](#performance-comparison)
13. [Directory Structure](#directory-structure)
14. [Installation Requirements](#installation-requirements)
15. [Build Instructions](#build-instructions)
16. [Execution Instructions](#execution-instructions)
17. [Testing Instructions](#testing-instructions)
18. [Sample Workloads](#sample-workloads)
19. [Example Output](#example-output)
20. [CSV Export](#csv-export)
21. [Limitations](#limitations)
22. [Future Enhancements](#future-enhancements)

---

## Overview

**ProcessLab** simulates single-core CPU scheduling for user-defined or predefined workloads. Every algorithm runs on an independent copy of the input processes so comparisons are deterministic, reproducible, and isolated from one another.

> **Note**: ProcessLab is an educational and analytical CPU scheduling simulator—not an actual operating system kernel.

## Problem Statement

Comparing CPU scheduling policies by hand is error-prone, especially for preemptive algorithms like Shortest Remaining Time First (SRTF) and Round Robin (RR) when processes arrive at staggered intervals or leave the CPU idle. Students and engineers need an accurate, verifiable, and easy-to-inspect tool that enforces OS invariants and presents quantitative trade-offs clearly.

## Objectives

- Implement five foundational CPU scheduling algorithms faithfully with deterministic tie-breaking.
- Enforce invariants: no execution before arrival, explicit CPU idle periods, accurate remaining-time tracking, and isolated workload copies.
- Demonstrate clean C++17 object-oriented architecture decoupled from terminal I/O.
- Compute mathematically correct per-process and aggregate performance metrics.
- Provide reproducible automated tests and spreadsheet-ready CSV reporting.

## Features

- Interactive, menu-driven CLI with strict input validation and recovery.
- Five scheduling policies: **FCFS**, **SJF**, **SRTF**, **Round Robin** (configurable quantum), and **Priority Scheduling** (non-preemptive, smaller number = higher priority).
- ASCII Gantt charts showing execution order, aligned timestamps, `IDLE` intervals, and preemption markers (`*`).
- Per-process statistics table and aggregate performance summaries (including context-switch counts).
- Side-by-side comparison of all five algorithms on identical workloads.
- Valid RFC-4180 CSV report export (per-process rows + summary section).
- Automated test suite configured for CTest covering normal, idle, simultaneous, tie-breaking, single-process, empty, and invalid-input cases.

## Technology Stack

- **Language**: C++17 (`std::vector`, `std::queue`, `std::priority_queue`, `std::unordered_set`, `std::unique_ptr`, `<algorithm>`)
- **Build System**: CMake (`>= 3.14`)
- **Testing**: CTest (6 standalone test executables)
- **External Dependencies**: None

## Architecture Overview

```mermaid
flowchart TD
    CLI["CLI Frontend (src/main.cpp)"] --> Scheduler["Scheduler"]
    Tests["CTest Suite (tests/*.cpp)"] --> Scheduler
    Scheduler --> Algo["SchedulingAlgorithm (abstract)"]
    Scheduler --> Analyzer["PerformanceAnalyzer"]
    Scheduler --> Gantt["GanttChart"]
    Algo --> FCFS["FCFS"]
    Algo --> SJF["SJF"]
    Algo --> SRTF["SRTF"]
    Algo --> RR["RoundRobin"]
    Algo --> Priority["PriorityScheduling"]
    FCFS --> Result["SimulationResult"]
    SJF --> Result
    SRTF --> Result
    RR --> Result
    Priority --> Result
    Analyzer --> CSV["CSV Report (reports/*.csv)"]
```

### Scheduling Workflow

```mermaid
flowchart LR
    A["Load or Add Processes"] --> B["Scheduler::run()"]
    B --> C["prepareProcesses(): clone, reset, sort (AT, ID)"]
    C --> D["Algorithm::schedule(): simulate CPU & timeline"]
    D --> E["PerformanceAnalyzer::analyze()"]
    E --> F["GanttChart / Tables / Comparison"]
    E --> G["CSV Report Export"]
```

### Process State Transitions

```mermaid
stateDiagram-v2
    [*] --> NEW : Construct / reset()
    NEW --> READY : Arrives (enqueued)
    READY --> RUNNING : Dispatched
    RUNNING --> READY : Preempted (SRTF / RR)
    RUNNING --> WAITING : Supported lifecycle state
    WAITING --> READY : Ready to resume
    RUNNING --> TERMINATED : remainingTime == 0
    TERMINATED --> [*]
```

## Class Responsibilities

| Class / Struct | Header | Responsibility |
|---|---|---|
| `Process` | `include/Process.h` | Encapsulates attributes, validation, lifecycle states, remaining time updates, and per-process metrics. |
| `SchedulingAlgorithm` | `include/SchedulingAlgorithm.h` | Abstract base class defining `schedule()`, `getName()`, `getShortName()`, `isPreemptive()`, and `prepareProcesses()`. |
| `FCFS` | `include/FCFS.h` | Non-preemptive First Come First Served scheduling. |
| `SJF` | `include/SJF.h` | Non-preemptive Shortest Job First using a min-heap. |
| `SRTF` | `include/SRTF.h` | Preemptive, event-driven Shortest Remaining Time First using a min-heap. |
| `RoundRobin` | `include/RoundRobin.h` | Time-quantum scheduling using a FIFO `std::queue`. |
| `PriorityScheduling` | `include/PriorityScheduling.h` | Non-preemptive priority scheduling (lower value = higher priority). |
| `Scheduler` | `include/Scheduler.h` | Owns the active algorithm via `std::unique_ptr`, coordinates simulations, comparisons, and CSV workload loading. |
| `GanttChart` | `include/GanttChart.h` | Renders ASCII Gantt charts with idle periods and preemption indicators. |
| `PerformanceAnalyzer` | `include/PerformanceAnalyzer.h` | Computes aggregate metrics, prints tables/comparisons, and exports RFC-4180 CSV reports. |
| `SimulationResult` | `include/SimulationResult.h` | Data structs (`ExecutionSegment`, `PerformanceMetrics`, `SimulationResult`) and `appendSegment()`. |

## OOP Concepts Demonstrated

```mermaid
classDiagram
    class SchedulingAlgorithm {
        <<abstract>>
        +~SchedulingAlgorithm()
        +schedule(processes) SimulationResult*
        +getName() string*
        +getShortName() string*
        +isPreemptive() bool*
        #prepareProcesses(input) vector~Process~
        #makeEmptyResult() SimulationResult
    }
    SchedulingAlgorithm <|-- FCFS
    SchedulingAlgorithm <|-- SJF
    SchedulingAlgorithm <|-- SRTF
    SchedulingAlgorithm <|-- RoundRobin
    SchedulingAlgorithm <|-- PriorityScheduling
```

- **Encapsulation**: `Process` protects all data members behind validated setters and `executeFor()`.
- **Abstraction**: `SchedulingAlgorithm` hides policy mechanics behind a concise pure-virtual interface.
- **Inheritance**: All five concrete policies inherit from `SchedulingAlgorithm` and reuse `prepareProcesses()`.
- **Runtime Polymorphism**: `Scheduler` executes any algorithm dynamically through `std::unique_ptr<SchedulingAlgorithm>`.
- **Composition**: `Scheduler` collaborates with `SchedulingAlgorithm`, `PerformanceAnalyzer`, and `GanttChart`.

See [docs/OOP_DESIGN.md](docs/OOP_DESIGN.md) for code examples.

## Scheduling Algorithms

| Algorithm | Preemptive | Selection Key | Tie-Breaker | Complexity |
|---|---|---|---|---|
| **FCFS** | No | Arrival time | Process ID | $O(n \log n)$ |
| **SJF** | No | Burst time | Arrival time, ID | $O(n \log n)$ |
| **SRTF** | Yes | Remaining time (strictly shorter preempts) | Arrival time, ID | $O(n \log n)$ |
| **Round Robin** | Yes | FIFO queue (time quantum $Q$) | Arrival order, ID (new arrivals queued before requeueing expired process) | $O(n \log n + S)$ |
| **Priority** | No | Priority (smaller = higher) | Arrival time, ID | $O(n \log n)$ |

See [docs/SCHEDULING_ALGORITHMS.md](docs/SCHEDULING_ALGORITHMS.md) for pseudocode and worked traces.

## Scheduling Formulas

- $\text{Turnaround Time} = \text{Completion Time} - \text{Arrival Time}$
- $\text{Waiting Time} = \text{Turnaround Time} - \text{Burst Time}$
- $\text{Response Time} = \text{First CPU Start Time} - \text{Arrival Time}$
- $\text{CPU Utilization} = \frac{\text{CPU Busy Time}}{\text{Total Simulation Time}} \times 100\%$
- $\text{Throughput} = \frac{\text{Completed Processes}}{\text{Total Simulation Time}}$

Total simulation time starts at `t = 0` and ends at the completion of the last process (so initial CPU idle gaps are reflected in utilization and throughput). See [docs/METRICS.md](docs/METRICS.md) for worked examples.

## Gantt Chart Format

```text
--- Gantt Chart: Shortest Remaining Time First (SRTF) ---
+------+------+------+------+--------+---------+----------+
| P1*  | P2*  |  P3  |  P2  |   P4   |   P1    |    P5    |
+------+------+------+------+--------+---------+----------+
0      2      4      5      7        11        16         22
Preemption events (*): P1 at t=2, P2 at t=4
```

- `IDLE` blocks represent periods when no process is ready to run.
- `*` marks segments where a process was preempted before finishing.
- Timestamps beneath vertical borders align exactly with segment start and finish times.

## Performance Comparison

Results on the standard five-process sample workload (`Q=2` for Round Robin):

| Algorithm | Avg Wait | Avg Turnaround | Avg Response | CPU Util | Throughput | Makespan | Switches |
|---|---:|---:|---:|---:|---:|---:|---:|
| FCFS | 5.80 | 10.20 | 5.80 | 100.00% | 0.2273 | 22 | 4 |
| SJF | 5.20 | 9.60 | 5.20 | 100.00% | 0.2273 | 22 | 4 |
| SRTF | 4.40 | 8.80 | 2.40 | 100.00% | 0.2273 | 22 | 6 |
| RR (Q=2) | 7.20 | 11.60 | 2.20 | 100.00% | 0.2273 | 22 | 11 |
| Priority | 6.40 | 10.80 | 6.40 | 100.00% | 0.2273 | 22 | 4 |

**Key takeaway**: On this workload, **SRTF** achieves the lowest average waiting (4.40) and turnaround (8.80) times, while **Round Robin (Q=2)** achieves the lowest average response time (2.20) at the cost of higher waiting time and 11 context switches. Different workloads yield different winners—no algorithm is universally optimal.

## Directory Structure

```text
ProcessLab/
|-- CMakeLists.txt
|-- README.md
|-- LICENSE
|-- .gitignore
|-- include/
|   |-- Process.h
|   |-- SchedulingAlgorithm.h
|   |-- FCFS.h
|   |-- SJF.h
|   |-- SRTF.h
|   |-- RoundRobin.h
|   |-- PriorityScheduling.h
|   |-- Scheduler.h
|   |-- GanttChart.h
|   |-- PerformanceAnalyzer.h
|   |-- SimulationResult.h
|-- src/
|   |-- Process.cpp
|   |-- FCFS.cpp
|   |-- SJF.cpp
|   |-- SRTF.cpp
|   |-- RoundRobin.cpp
|   |-- PriorityScheduling.cpp
|   |-- Scheduler.cpp
|   |-- GanttChart.cpp
|   |-- PerformanceAnalyzer.cpp
|   |-- main.cpp
|-- tests/
|   |-- CMakeLists.txt
|   |-- test_fcfs.cpp
|   |-- test_sjf.cpp
|   |-- test_srtf.cpp
|   |-- test_round_robin.cpp
|   |-- test_priority.cpp
|   |-- test_metrics.cpp
|-- docs/
|   |-- ARCHITECTURE.md
|   |-- OOP_DESIGN.md
|   |-- SCHEDULING_ALGORITHMS.md
|   |-- METRICS.md
|   |-- SAMPLE_OUTPUT.md
|-- examples/
|   |-- sample_workload.csv
|-- reports/
|   |-- .gitkeep
```

## Installation Requirements

- A C++17 compiler: GCC (`g++`), Clang (`clang++`), or MSVC (with Windows SDK)
- CMake `>= 3.14` (includes CTest)

On Windows (if not already installed):
```powershell
winget install Kitware.CMake
winget install BrechtSanders.WinLibs.POSIX.UCRT
```

## Build Instructions

### Using CMake (recommended)

```bash
cmake -S . -B build
cmake --build build -j
```

### Direct compilation with g++ (without CMake)

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/Process.cpp -o build/Process.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/FCFS.cpp -o build/FCFS.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/SJF.cpp -o build/SJF.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/SRTF.cpp -o build/SRTF.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/RoundRobin.cpp -o build/RoundRobin.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/PriorityScheduling.cpp -o build/PriorityScheduling.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/Scheduler.cpp -o build/Scheduler.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/GanttChart.cpp -o build/GanttChart.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -c src/PerformanceAnalyzer.cpp -o build/PerformanceAnalyzer.o
ar rcs build/libprocesslab_core.a build/*.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp build/libprocesslab_core.a -o build/processlab
```

*(On MinGW GCC 6.3, substitute `-std=c++1z` for `-std=c++17`.)*

## Execution Instructions

```bash
./build/processlab          # Linux / macOS
.\build\processlab.exe      # Windows
```

Menu options:
1. Add custom process (validates ID uniqueness, arrival ≥ 0, burst > 0, priority ≥ 0)
2. Load predefined sample workload (`P1`–`P5`)
3. Display current process list
4. Run FCFS Scheduling
5. Run SJF Scheduling
6. Run SRTF Scheduling
7. Run Round Robin Scheduling (prompts for time quantum > 0)
8. Run Priority Scheduling
9. Compare All Algorithms
10. Display Process Statistics (from latest run or comparison)
11. Display Gantt Chart (from latest run or comparison)
12. Export Simulation Report (CSV)
0. Exit

## Testing Instructions

With CTest:
```bash
ctest --test-dir build --output-on-failure
```

Test suites verify actual scheduling outcomes against hand-calculated expected values:
- `test_fcfs.cpp`: Sample workload, CPU idle periods, unsorted arrivals, simultaneous arrivals, empty & single process, input immutability.
- `test_sjf.cpp`: Shortest-job selection, tie-breaking, simultaneous arrivals, idle periods, empty workload.
- `test_srtf.cpp`: Preemption events, remaining-time updates, no spurious preemption on ties, idle periods.
- `test_round_robin.cpp`: Quantum `Q=2` and `Q=4`, arrival-before-requeue rule, simultaneous arrivals, idle gap, invalid quantum rejection.
- `test_priority.cpp`: Priority ordering (smaller = higher), equal-priority tie-breaking, idle periods.
- `test_metrics.cpp`: `Process` validation, idle-time utilization/throughput formulas, `compareAll()` invariants, RFC-4180 CSV export, Gantt chart idle rendering.

## Sample Workloads

Predefined sample workload (`examples/sample_workload.csv` and CLI Option 2):

| Process | Arrival Time | Burst Time | Priority |
|---|---:|---:|---:|
| P1 | 0 | 7 | 2 |
| P2 | 2 | 4 | 1 |
| P3 | 4 | 1 | 3 |
| P4 | 5 | 4 | 2 |
| P5 | 6 | 6 | 4 |

Additional scenarios (simultaneous arrivals, CPU idle gaps, single process, late arrivals after idle, equal priorities, and multiple Round Robin quanta) are exercised in `tests/`.

## Example Output

See [docs/SAMPLE_OUTPUT.md](docs/SAMPLE_OUTPUT.md) for full verified output across all five algorithms, the comparison table, CSV export, and test runs.

## CSV Export

Select menu option **12** after running an algorithm (options 4–8) or comparing all algorithms (option 9). Pressing Enter saves to `reports/processlab_report.csv`, or specify a custom path.

The exported CSV contains two spreadsheet-friendly sections:
1. Per-process rows: `Algorithm,ProcessID,ProcessName,ArrivalTime,BurstTime,Priority,CompletionTime,WaitingTime,TurnaroundTime,ResponseTime`
2. Summary section: `Algorithm,AverageWaitingTime,AverageTurnaroundTime,AverageResponseTime,CPUUtilizationPercent,Throughput,TotalExecutionTime,CPUBusyTime,CPUIdleTime,ContextSwitches`

Fields containing commas (such as `"Round Robin (RR, Q=2)"`) are properly RFC-4180 quoted.

## Limitations

- Single-core CPU scheduling only (no multi-core affinity or load balancing).
- Context-switch overhead is modeled as zero simulated time units.
- CPU-bound processes only (no I/O burst queues or blocking simulation).
- Priority scheduling is non-preemptive.
- Workload CSV loading is provided via `Scheduler::loadWorkloadFromCSV()` in the core library rather than a dedicated CLI menu item.

## Future Enhancements

- Preemptive Priority Scheduling and Priority Aging to prevent starvation.
- Multi-Level Feedback Queue (MLFQ) and Multi-Level Queue (MLQ) schedulers.
- Configurable context-switch penalty time.
- CLI menu option to import custom CSV workloads directly from `examples/`.
- Multi-core CPU scheduling and I/O burst simulation.

## Documentation Index

- [Architecture Overview](docs/ARCHITECTURE.md)
- [OOP Design](docs/OOP_DESIGN.md)
- [Scheduling Algorithms](docs/SCHEDULING_ALGORITHMS.md)
- [Performance Metrics](docs/METRICS.md)
- [Verified Sample Output](docs/SAMPLE_OUTPUT.md)

## License

Licensed under the [MIT License](LICENSE).
