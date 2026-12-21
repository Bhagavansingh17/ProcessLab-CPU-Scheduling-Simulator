#include "Process.h"

#include <iomanip>
#include <stdexcept>
#include <utility>

namespace processlab {

std::string processStateToString(ProcessState state) {
    switch (state) {
        case ProcessState::NEW:        return "NEW";
        case ProcessState::READY:      return "READY";
        case ProcessState::RUNNING:    return "RUNNING";
        case ProcessState::WAITING:    return "WAITING";
        case ProcessState::TERMINATED: return "TERMINATED";
    }
    return "UNKNOWN";
}

Process::Process(int id, std::string name, int arrivalTime, int burstTime, int priority)
    : id_(id),
      name_(std::move(name)),
      arrivalTime_(arrivalTime),
      burstTime_(burstTime),
      remainingTime_(burstTime),
      priority_(priority),
      firstStartTime_(-1),
      completionTime_(-1),
      waitingTime_(0),
      turnaroundTime_(0),
      responseTime_(0),
      state_(ProcessState::NEW) {
    if (id_ <= 0) {
        throw std::invalid_argument("Process ID must be a positive integer.");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Process name must not be empty.");
    }
    if (arrivalTime_ < 0) {
        throw std::invalid_argument("Arrival time cannot be negative.");
    }
    if (burstTime_ <= 0) {
        throw std::invalid_argument("Burst time must be greater than zero.");
    }
    if (priority_ < 0) {
        throw std::invalid_argument("Priority cannot be negative.");
    }
}

int Process::getId() const noexcept { return id_; }
const std::string& Process::getName() const noexcept { return name_; }
int Process::getArrivalTime() const noexcept { return arrivalTime_; }
int Process::getBurstTime() const noexcept { return burstTime_; }
int Process::getRemainingTime() const noexcept { return remainingTime_; }
int Process::getPriority() const noexcept { return priority_; }
int Process::getFirstStartTime() const noexcept { return firstStartTime_; }
int Process::getCompletionTime() const noexcept { return completionTime_; }
int Process::getWaitingTime() const noexcept { return waitingTime_; }
int Process::getTurnaroundTime() const noexcept { return turnaroundTime_; }
int Process::getResponseTime() const noexcept { return responseTime_; }
ProcessState Process::getState() const noexcept { return state_; }

bool Process::hasStarted() const noexcept { return firstStartTime_ >= 0; }
bool Process::isCompleted() const noexcept { return state_ == ProcessState::TERMINATED; }

void Process::setName(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Process name must not be empty.");
    }
    name_ = name;
}

void Process::setArrivalTime(int arrivalTime) {
    if (arrivalTime < 0) {
        throw std::invalid_argument("Arrival time cannot be negative.");
    }
    arrivalTime_ = arrivalTime;
}

void Process::setBurstTime(int burstTime) {
    if (burstTime <= 0) {
        throw std::invalid_argument("Burst time must be greater than zero.");
    }
    burstTime_ = burstTime;
    remainingTime_ = burstTime;
}

void Process::setPriority(int priority) {
    if (priority < 0) {
        throw std::invalid_argument("Priority cannot be negative.");
    }
    priority_ = priority;
}

void Process::setState(ProcessState state) noexcept {
    state_ = state;
}

void Process::setCompletionTime(int completionTime) {
    if (completionTime < arrivalTime_) {
        throw std::invalid_argument("Completion time cannot precede arrival time.");
    }
    completionTime_ = completionTime;
}

void Process::updateRemainingTime(int executedUnits) {
    if (executedUnits < 0 || executedUnits > remainingTime_) {
        throw std::invalid_argument("Executed units must be between 0 and remaining burst time.");
    }
    remainingTime_ -= executedUnits;
}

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

void Process::calculateMetrics() {
    if (completionTime_ < 0) {
        throw std::logic_error("Cannot calculate metrics before process completes.");
    }
    if (firstStartTime_ < 0) {
        throw std::logic_error("Cannot calculate metrics before process starts.");
    }

    turnaroundTime_ = completionTime_ - arrivalTime_;
    waitingTime_ = turnaroundTime_ - burstTime_;
    responseTime_ = firstStartTime_ - arrivalTime_;
}

void Process::reset() noexcept {
    remainingTime_ = burstTime_;
    firstStartTime_ = -1;
    completionTime_ = -1;
    waitingTime_ = 0;
    turnaroundTime_ = 0;
    responseTime_ = 0;
    state_ = ProcessState::NEW;
}

void Process::display(std::ostream& os) const {
    os << std::left
       << std::setw(6) << id_
       << std::setw(10) << name_
       << std::right
       << std::setw(8) << arrivalTime_
       << std::setw(8) << burstTime_
       << std::setw(10) << priority_
       << "  " << std::left << std::setw(11) << processStateToString(state_);
    os << '\n';
}

} // namespace processlab
