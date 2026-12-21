#include "PerformanceAnalyzer.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace processlab {

namespace {

std::string escapeCSV(const std::string& field) {
    bool needsQuotes = false;
    for (char ch : field) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            needsQuotes = true;
            break;
        }
    }
    if (!needsQuotes) {
        return field;
    }
    std::string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += '"';
    return escaped;
}

} // namespace

PerformanceMetrics PerformanceAnalyzer::analyze(const SimulationResult& result) const {
    PerformanceMetrics metrics;
    if (result.processes.empty()) {
        return metrics;
    }

    double sumWaiting = 0.0;
    double sumTurnaround = 0.0;
    double sumResponse = 0.0;
    int maxCompletion = 0;

    for (const Process& proc : result.processes) {
        if (proc.isCompleted()) {
            sumWaiting += proc.getWaitingTime();
            sumTurnaround += proc.getTurnaroundTime();
            sumResponse += proc.getResponseTime();
            if (proc.getCompletionTime() > maxCompletion) {
                maxCompletion = proc.getCompletionTime();
            }
            ++metrics.completedProcesses;
        }
    }

    int busyTime = 0;
    int idleTime = 0;
    int lastProcessId = -1;
    int contextSwitches = 0;
    int timelineEnd = 0;

    for (const ExecutionSegment& seg : result.timeline) {
        if (seg.isIdle) {
            idleTime += seg.duration();
        } else {
            busyTime += seg.duration();
            if (lastProcessId != -1 && seg.processId != lastProcessId) {
                ++contextSwitches;
            }
            lastProcessId = seg.processId;
        }
        if (seg.endTime > timelineEnd) {
            timelineEnd = seg.endTime;
        }
    }

    const int totalSimTime = (timelineEnd > maxCompletion) ? timelineEnd : maxCompletion;
    metrics.totalExecutionTime = totalSimTime;
    metrics.totalBusyTime = busyTime;
    metrics.totalIdleTime = idleTime;
    metrics.contextSwitches = contextSwitches;

    if (metrics.completedProcesses > 0) {
        const double count = static_cast<double>(metrics.completedProcesses);
        metrics.averageWaitingTime = sumWaiting / count;
        metrics.averageTurnaroundTime = sumTurnaround / count;
        metrics.averageResponseTime = sumResponse / count;
    }

    if (totalSimTime > 0) {
        const double totalD = static_cast<double>(totalSimTime);
        metrics.cpuUtilization = (static_cast<double>(busyTime) / totalD) * 100.0;
        metrics.throughput = static_cast<double>(metrics.completedProcesses) / totalD;
    }

    return metrics;
}

void PerformanceAnalyzer::displayProcessTable(const SimulationResult& result,
                                              std::ostream& os) const {
    os << "\n--- Process Statistics: " << result.algorithmName << " ---\n";
    if (result.processes.empty()) {
        os << "(No processes simulated.)\n";
        return;
    }

    os << std::left
       << std::setw(5) << "ID"
       << std::setw(8) << "Name"
       << std::right
       << std::setw(8) << "Arrival"
       << std::setw(7) << "Burst"
       << std::setw(10) << "Priority"
       << std::setw(12) << "Completion"
       << std::setw(9) << "Waiting"
       << std::setw(12) << "Turnaround"
       << std::setw(10) << "Response"
       << '\n';
    os << std::string(81, '-') << '\n';

    for (const Process& proc : result.processes) {
        os << std::left
           << std::setw(5) << proc.getId()
           << std::setw(8) << proc.getName()
           << std::right
           << std::setw(8) << proc.getArrivalTime()
           << std::setw(7) << proc.getBurstTime()
           << std::setw(10) << proc.getPriority()
           << std::setw(12) << proc.getCompletionTime()
           << std::setw(9) << proc.getWaitingTime()
           << std::setw(12) << proc.getTurnaroundTime()
           << std::setw(10) << proc.getResponseTime()
           << '\n';
    }
    os << std::string(81, '-') << '\n';
}

void PerformanceAnalyzer::displaySummary(const SimulationResult& result,
                                         std::ostream& os) const {
    const PerformanceMetrics& m = result.metrics;
    os << std::fixed << std::setprecision(2);
    os << "\nPerformance Summary (" << result.algorithmName << "):\n";
    os << "  Average Waiting Time    : " << m.averageWaitingTime << " units\n";
    os << "  Average Turnaround Time : " << m.averageTurnaroundTime << " units\n";
    os << "  Average Response Time   : " << m.averageResponseTime << " units\n";
    os << "  CPU Utilization         : " << m.cpuUtilization << "%\n";
    os << "  Throughput              : " << std::setprecision(4) << m.throughput << " processes/unit time\n";
    os << "  Total Simulation Time   : " << m.totalExecutionTime << " units\n";
    os << "  CPU Busy / Idle Time    : " << m.totalBusyTime << " / " << m.totalIdleTime << " units\n";
    os << "  Context Switches        : " << m.contextSwitches << '\n';
    os << std::defaultfloat;
}

void PerformanceAnalyzer::displayComparison(const std::vector<SimulationResult>& results,
                                            std::ostream& os) const {
    os << "\n=========================================================================================\n";
    os << "                          ALGORITHM PERFORMANCE COMPARISON\n";
    os << "=========================================================================================\n";

    if (results.empty()) {
        os << "(No simulation results to compare.)\n";
        return;
    }

    os << std::left << std::setw(14) << "Algorithm"
       << std::right
       << std::setw(11) << "Avg Wait"
       << std::setw(11) << "Avg Turn."
       << std::setw(11) << "Avg Resp."
       << std::setw(11) << "CPU Util%"
       << std::setw(12) << "Throughput"
       << std::setw(10) << "Makespan"
       << std::setw(9) << "Switches"
       << '\n';
    os << std::string(89, '-') << '\n';

    os << std::fixed;
    for (const SimulationResult& res : results) {
        const PerformanceMetrics& m = res.metrics;
        os << std::left << std::setw(14) << res.shortName
           << std::right
           << std::setprecision(2)
           << std::setw(11) << m.averageWaitingTime
           << std::setw(11) << m.averageTurnaroundTime
           << std::setw(11) << m.averageResponseTime
           << std::setw(10) << m.cpuUtilization << '%'
           << std::setprecision(4)
           << std::setw(12) << m.throughput
           << std::setw(10) << m.totalExecutionTime
           << std::setw(9) << m.contextSwitches
           << '\n';
    }
    os << std::string(89, '-') << '\n';
    os << "Note: Optimal scheduling depends on workload characteristics; no algorithm is universally best.\n";
    os << std::defaultfloat;
}

void PerformanceAnalyzer::exportToCSV(const std::vector<SimulationResult>& results,
                                      const std::string& filePath) const {
    if (results.empty()) {
        throw std::invalid_argument("No simulation results available to export.");
    }

    std::ofstream out(filePath, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Failed to open report file for writing: " + filePath);
    }

    out << std::fixed << std::setprecision(4);

    // Section 1: Per-process scheduling results
    out << "Algorithm,ProcessID,ProcessName,ArrivalTime,BurstTime,Priority,"
           "CompletionTime,WaitingTime,TurnaroundTime,ResponseTime\n";

    for (const SimulationResult& res : results) {
        for (const Process& proc : res.processes) {
            out << escapeCSV(res.algorithmName) << ','
                << proc.getId() << ','
                << escapeCSV(proc.getName()) << ','
                << proc.getArrivalTime() << ','
                << proc.getBurstTime() << ','
                << proc.getPriority() << ','
                << proc.getCompletionTime() << ','
                << proc.getWaitingTime() << ','
                << proc.getTurnaroundTime() << ','
                << proc.getResponseTime() << '\n';
        }
    }

    // Section 2: Algorithm performance summary
    out << "\nSummary\n";
    out << "Algorithm,AverageWaitingTime,AverageTurnaroundTime,AverageResponseTime,"
           "CPUUtilizationPercent,Throughput,TotalExecutionTime,CPUBusyTime,CPUIdleTime,ContextSwitches\n";

    for (const SimulationResult& res : results) {
        const PerformanceMetrics& m = res.metrics;
        out << escapeCSV(res.algorithmName) << ','
            << m.averageWaitingTime << ','
            << m.averageTurnaroundTime << ','
            << m.averageResponseTime << ','
            << m.cpuUtilization << ','
            << m.throughput << ','
            << m.totalExecutionTime << ','
            << m.totalBusyTime << ','
            << m.totalIdleTime << ','
            << m.contextSwitches << '\n';
    }

    if (!out.good()) {
        throw std::runtime_error("Error occurred while writing CSV report: " + filePath);
    }
}

void PerformanceAnalyzer::exportToCSV(const SimulationResult& result,
                                      const std::string& filePath) const {
    exportToCSV(std::vector<SimulationResult>{result}, filePath);
}

} // namespace processlab
