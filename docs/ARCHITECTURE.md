# Architecture Overview

ProcessLab is structured as a modular C++17 simulation library (`processlab_core`) decoupled from a thin interactive command-line frontend (`processlab`) and an automated CTest suite (`tests/`).

## Module Layout

| Module | Files | Responsibility |
|---|---|---|
| Domain Model | `Process.h`, `Process.cpp` | Encapsulates process attributes, lifecycle states, input validation, execution progress, and per-process metric calculations. |
| Result Model | `SimulationResult.h` | Defines `ExecutionSegment`, `PerformanceMetrics`, `SimulationResult`, and timeline segment coalescing (`appendSegment`). |
| Strategy Interface | `SchedulingAlgorithm.h` | Abstract base class defining the polymorphic `schedule()` contract and shared deterministic preparation helper (`prepareProcesses`). |
| Scheduling Policies | `FCFS.*`, `SJF.*`, `SRTF.*`, `RoundRobin.*`, `PriorityScheduling.*` | Concrete implementations of each CPU scheduling algorithm operating strictly on independent copies of input processes. |
| Orchestrator | `Scheduler.h`, `Scheduler.cpp` | Owns the active `SchedulingAlgorithm` via `std::unique_ptr`, runs simulations, coordinates `PerformanceAnalyzer` and `GanttChart`, and provides workload loading helpers. |
| Visualization | `GanttChart.h`, `GanttChart.cpp` | Formats ASCII Gantt charts displaying execution order, timestamps, `IDLE` intervals, and preemption markers (`*`). |
| Analytics & Export | `PerformanceAnalyzer.h`, `PerformanceAnalyzer.cpp` | Computes aggregate metrics, renders tables/comparisons, and exports RFC-4180 CSV reports with per-process rows and summaries. |
| CLI Frontend | `src/main.cpp` | Menu-driven terminal interface with strict input validation and zero scheduling logic. |

## Layered Architecture

```mermaid
flowchart TD
    CLI["CLI Frontend (src/main.cpp)"] --> Scheduler["Scheduler"]
    Tests["CTest Executables (tests/*.cpp)"] --> Scheduler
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
    Result --> Process["Process"]
    Result --> Segment["ExecutionSegment"]
    Analyzer --> CSV["CSV Report (reports/*.csv)"]
```

## Simulation Data Flow

1. The caller (`main.cpp` or a test) supplies a `const std::vector<Process>&` workload to `Scheduler`.
2. `Scheduler::run()` delegates to the active `SchedulingAlgorithm::schedule()`.
3. The algorithm calls `SchedulingAlgorithm::prepareProcesses()`, which clones every `Process`, calls `reset()`, and sorts deterministically by `(arrivalTime, id)`.
4. The algorithm simulates CPU dispatch, idle periods, and preemption (for SRTF and Round Robin), producing terminated `Process` snapshots and a timeline of `ExecutionSegment` entries.
5. `Scheduler::run()` sorts the resulting process snapshots by process ID and invokes `PerformanceAnalyzer::analyze()` as the single source of truth for aggregate metrics.
6. The caller passes the `SimulationResult` to `GanttChart::render()`, `PerformanceAnalyzer::displayProcessTable()`, `PerformanceAnalyzer::displayComparison()`, or `PerformanceAnalyzer::exportToCSV()`.

## Design Principles

- **Separation of Concerns**: Scheduling algorithms contain zero terminal I/O. `main.cpp` contains zero scheduling math.
- **Immutability of Input Workloads**: Every algorithm receives and transforms an independent copy of input processes so consecutive simulations never interfere.
- **Single Source of Truth**: Aggregate performance metrics are always computed centrally by `PerformanceAnalyzer::analyze()`.
- **Deterministic Behavior**: Ties are consistently resolved using `(arrivalTime, id)` so outputs are reproducible across runs and platforms.
- **Zero External Dependencies**: Built purely with standard C++17 and STL containers.
