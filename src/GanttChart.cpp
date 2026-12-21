#include "GanttChart.h"

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

namespace processlab {

void GanttChart::render(const SimulationResult& result, std::ostream& os) const {
    os << "\n--- Gantt Chart: " << result.algorithmName << " ---\n";

    if (result.timeline.empty()) {
        os << "(No execution timeline available.)\n";
        return;
    }

    std::vector<std::size_t> cellWidths;
    cellWidths.reserve(result.timeline.size());

    for (const ExecutionSegment& seg : result.timeline) {
        const std::string tag = seg.preempted ? (seg.label + "*") : seg.label;
        const std::size_t minWidth = std::max<std::size_t>(tag.size() + 2, 6);
        // Scale width gently with duration while keeping output compact on 80-120 col terminals
        const std::size_t scaled = std::min<std::size_t>(static_cast<std::size_t>(seg.duration()) + 4, 14);
        cellWidths.push_back(std::max(minWidth, scaled));
    }

    // Build top/bottom borders and label bar
    std::string border;
    std::string body;
    for (std::size_t i = 0; i < result.timeline.size(); ++i) {
        const ExecutionSegment& seg = result.timeline[i];
        const std::size_t w = cellWidths[i];
        const std::string tag = seg.preempted ? (seg.label + "*") : seg.label;
        const std::size_t padTotal = (w > tag.size()) ? (w - tag.size()) : 0;
        const std::size_t padLeft = padTotal / 2;
        const std::size_t padRight = padTotal - padLeft;

        border += '+' + std::string(w, '-');
        body += '|' + std::string(padLeft, ' ') + tag + std::string(padRight, ' ');
    }
    border += '+';
    body += '|';

    // Align timestamps directly beneath segment boundaries
    std::string timestamps;
    std::size_t cursor = 0;
    for (std::size_t i = 0; i < result.timeline.size(); ++i) {
        const std::string tStr = std::to_string(result.timeline[i].startTime);
        if (timestamps.size() < cursor) {
            timestamps.append(cursor - timestamps.size(), ' ');
        }
        timestamps += tStr;
        cursor += cellWidths[i] + 1;
    }
    const std::string endStr = std::to_string(result.timeline.back().endTime);
    if (timestamps.size() < cursor) {
        timestamps.append(cursor - timestamps.size(), ' ');
    }
    timestamps += endStr;

    os << border << '\n'
       << body << '\n'
       << border << '\n'
       << timestamps << '\n';

    // List preemption events explicitly if any occurred
    bool hasPreemption = false;
    for (const ExecutionSegment& seg : result.timeline) {
        if (seg.preempted) {
            if (!hasPreemption) {
                os << "Preemption events (*): ";
                hasPreemption = true;
            } else {
                os << ", ";
            }
            os << seg.label << " at t=" << seg.endTime;
        }
    }
    if (hasPreemption) {
        os << '\n';
    }
}

std::string GanttChart::format(const SimulationResult& result) const {
    std::ostringstream oss;
    render(result, oss);
    return oss.str();
}

} // namespace processlab
