# Object-Oriented Design

ProcessLab applies core object-oriented principles meaningfully across a small, focused set of classes rather than using unnecessary abstractions.

## 1. Encapsulation (`Process`)

All mutable fields in `Process` (`id_`, `name_`, `arrivalTime_`, `burstTime_`, `remainingTime_`, `priority_`, `firstStartTime_`, `completionTime_`, `waitingTime_`, `turnaroundTime_`, `responseTime_`, `state_`) are `private`.

State mutations go through validated methods:

```cpp
void Process::executeFor(int duration, int currentTime) {
    if (isCompleted()) {
        throw std::logic_error("Cannot execute a terminated process.");
    }
    if (currentTime < arrivalTime_) {
        throw std::logic_error("Process cannot execute before its arrival time.");
    }
    if (duration <= 0 || duration > remainingTime_) {
        throw std::invalid_argument("Execution duration must be in (0, remainingTime].");
    }

    if (!hasStarted()) {
        firstStartTime_ = currentTime;
    }

    state_ = ProcessState::RUNNING;
    updateRemainingTime(duration);

    if (remainingTime_ == 0) {
        completionTime_ = currentTime + duration;
        state_ = ProcessState::TERMINATED;
        calculateMetrics();
    }
}
```

This guarantees invariants such as:
- A process never executes before its arrival time.
- Remaining time never drops below zero.
- `firstStartTime_` is captured exactly once on first dispatch.
- Completion metrics are always calculated from consistent state.

## 2. Abstraction (`SchedulingAlgorithm`)

`SchedulingAlgorithm` defines the minimal interface required by `Scheduler` to execute any scheduling policy without knowing its internal data structures:

```cpp
class SchedulingAlgorithm {
public:
    virtual ~SchedulingAlgorithm() = default;
    virtual SimulationResult schedule(const std::vector<Process>& processes) const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getShortName() const = 0;
    virtual bool isPreemptive() const noexcept = 0;
protected:
    static std::vector<Process> prepareProcesses(const std::vector<Process>& input);
    SimulationResult makeEmptyResult() const;
};
```

A `virtual` destructor ensures derived algorithm instances owned through `std::unique_ptr<SchedulingAlgorithm>` are destroyed safely.

## 3. Inheritance

All five scheduling algorithms inherit publicly from `SchedulingAlgorithm`:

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

Common preparation logic (`prepareProcesses`) and result metadata initialization (`makeEmptyResult`) live in the base class to avoid code duplication across all five implementations.

## 4. Runtime Polymorphism (`Scheduler`)

`Scheduler` stores a `std::unique_ptr<SchedulingAlgorithm>` and dispatches algorithms dynamically at runtime:

```cpp
SimulationResult Scheduler::run(const std::vector<Process>& processes) const {
    if (!algorithm_) {
        throw std::logic_error("No scheduling algorithm selected.");
    }
    SimulationResult result = algorithm_->schedule(processes);
    ...
    result.metrics = analyzer_.analyze(result);
    return result;
}
```

In `Scheduler::compareAll()`, all five concrete strategies are placed in a `std::vector<std::unique_ptr<SchedulingAlgorithm>>` and executed uniformly through the same `Scheduler::run()` code path.

## 5. Composition

`Scheduler` composes three collaborating components instead of inheriting from them:
- `std::unique_ptr<SchedulingAlgorithm> algorithm_` (owned strategy, replaceable at runtime)
- `PerformanceAnalyzer analyzer_` (metrics calculation, comparison tables, CSV export)
- `GanttChart ganttChart_` (ASCII timeline rendering)

## 6. Process State Transitions

`ProcessState` models the standard five-state OS lifecycle:

```mermaid
stateDiagram-v2
    [*] --> NEW : Process constructed / reset()
    NEW --> READY : Arrives (enqueued)
    READY --> RUNNING : Dispatched by CPU scheduler
    RUNNING --> READY : Preempted (SRTF / RR quantum expired)
    RUNNING --> WAITING : Supported enum state
    WAITING --> READY : Ready to resume
    RUNNING --> TERMINATED : remainingTime == 0
    TERMINATED --> [*]
```

## 7. STL Usage & Modern C++ Practices

- `std::vector`: Process collections, execution timelines, comparison results.
- `std::queue`: FIFO ready queue in `RoundRobin`.
- `std::priority_queue`: Min-heaps in `SJF`, `SRTF`, and `PriorityScheduling`.
- `std::algorithm` (`std::sort`, `std::min`, `std::max`): Deterministic ordering and event bounds.
- `std::unordered_set`: Duplicate process ID detection in CSV loader and CLI.
- `std::unique_ptr`: RAII ownership of polymorphic scheduling algorithms.
- `const` correctness and `noexcept` on read-only accessors and helpers.
