#ifndef PROCESSLAB_PROCESS_H
#define PROCESSLAB_PROCESS_H

#include <iostream>
#include <string>

namespace processlab {

/**
 * @brief Lifecycle states of a simulated process.
 */
enum class ProcessState {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

/**
 * @brief Converts a ProcessState enum value to a readable string.
 */
std::string processStateToString(ProcessState state);

/**
 * @brief Represents an individual process in the CPU scheduling simulator.
 *
 * Encapsulates scheduling attributes, execution progress, lifecycle state,
 * and calculated performance metrics with input validation.
 * Lower numeric priority values represent higher scheduling priority.
 */
class Process {
public:
    Process(int id, std::string name, int arrivalTime, int burstTime, int priority = 0);

    // Getters
    int getId() const noexcept;
    const std::string& getName() const noexcept;
    int getArrivalTime() const noexcept;
    int getBurstTime() const noexcept;
    int getRemainingTime() const noexcept;
    int getPriority() const noexcept;
    int getFirstStartTime() const noexcept;
    int getCompletionTime() const noexcept;
    int getWaitingTime() const noexcept;
    int getTurnaroundTime() const noexcept;
    int getResponseTime() const noexcept;
    ProcessState getState() const noexcept;

    bool hasStarted() const noexcept;
    bool isCompleted() const noexcept;

    // Validated setters
    void setName(const std::string& name);
    void setArrivalTime(int arrivalTime);
    void setBurstTime(int burstTime);
    void setPriority(int priority);
    void setState(ProcessState state) noexcept;
    void setCompletionTime(int completionTime);

    /**
     * @brief Decreases remaining burst time by a validated amount.
     */
    void updateRemainingTime(int executedUnits);

    /**
     * @brief Executes the process on the CPU starting at currentTime for duration units.
     *
     * Records first start time if this is the first dispatch, updates remaining
     * time, transitions state, and computes final metrics when completed.
     */
    void executeFor(int duration, int currentTime);

    /**
     * @brief Calculates turnaround, waiting, and response times after completion.
     *
     * Turnaround Time = Completion Time - Arrival Time
     * Waiting Time    = Turnaround Time - Burst Time
     * Response Time   = First CPU Start Time - Arrival Time
     */
    void calculateMetrics();

    /**
     * @brief Resets runtime execution state so the process can be simulated again.
     */
    void reset() noexcept;

    /**
     * @brief Displays process details in a formatted row to the given output stream.
     */
    void display(std::ostream& os = std::cout) const;

private:
    int id_;
    std::string name_;
    int arrivalTime_;
    int burstTime_;
    int remainingTime_;
    int priority_;

    int firstStartTime_;
    int completionTime_;
    int waitingTime_;
    int turnaroundTime_;
    int responseTime_;
    ProcessState state_;
};

} // namespace processlab

#endif // PROCESSLAB_PROCESS_H
