# Performance Metrics

This document defines every scheduling metric calculated by `Process` and `PerformanceAnalyzer`, along with assumptions and a numerical example.

## Per-Process Formulas

For a process $P_i$ with arrival time $AT_i$, burst time $BT_i$, first CPU dispatch time $ST_i$, and completion time $CT_i$:

| Metric | Formula | Description |
|---|---|---|
| **Turnaround Time** ($TT_i$) | $CT_i - AT_i$ | Total elapsed time from arrival to completion. |
| **Waiting Time** ($WT_i$) | $TT_i - BT_i$ | Total time spent waiting in the ready queue (not executing). |
| **Response Time** ($RT_i$) | $ST_i - AT_i$ | Delay between arrival and the very first time the process receives the CPU. |

For non-preemptive algorithms (FCFS, SJF, non-preemptive Priority), every process executes uninterrupted once started, so $WT_i = RT_i$. For preemptive algorithms (SRTF, Round Robin), $RT_i \le WT_i$ in general.

## Aggregate Formulas

Given $n$ completed processes, total CPU busy time $T_{\text{busy}}$, total CPU idle time $T_{\text{idle}}$, and total simulation time $T_{\text{total}}$:

| Metric | Formula | Notes |
|---|---|---|
| **Average Waiting Time** | $\frac{1}{n} \sum_{i=1}^{n} WT_i$ | Lower indicates less queueing delay. |
| **Average Turnaround Time** | $\frac{1}{n} \sum_{i=1}^{n} TT_i$ | Lower indicates faster job completion. |
| **Average Response Time** | $\frac{1}{n} \sum_{i=1}^{n} RT_i$ | Lower indicates better interactivity. |
| **Total Simulation Time (Makespan)** | $\max(CT_i)$ starting from $t = 0$ | Includes any initial CPU idle gap `[0, min(AT)]`. |
| **CPU Utilization** | $\frac{T_{\text{busy}}}{T_{\text{total}}} \times 100\%$ | Fraction of total simulation time spent running processes. |
| **Throughput** | $\frac{n}{T_{\text{total}}}$ | Completed processes per unit of simulation time. |
| **Context Switches** | Count of non-idle transitions where `processId` changes | Tracks scheduling switch frequency across the timeline. |

## Assumptions & Conventions

1. **Zero Context-Switch Overhead**: Switching between processes takes 0 simulated time units; switch counts are still reported to highlight overhead trade-offs (e.g., Round Robin vs. FCFS).
2. **Time Starts at $t = 0$**: If the earliest arriving process arrives at $t = 2$, the interval `[0, 2]` is modeled explicitly as `IDLE`, so $T_{\text{total}}$ includes that initial idle gap.
3. **Single-Core CPU**: Only one process executes during any interval.
4. **CPU-Bound Workloads**: Processes execute purely on the CPU without blocking for I/O (though `ProcessState::WAITING` is included in the lifecycle enum for completeness).
5. **Empty Workloads**: When $n = 0$, all aggregate metrics report `0`.

## Worked Numerical Example (FCFS with CPU Idle Time)

Suppose two processes run under FCFS:
- `P1`: $AT = 2, BT = 4$
- `P2`: $AT = 10, BT = 4$

Timeline: `IDLE [0, 2]`, `P1 [2, 6]`, `IDLE [6, 10]`, `P2 [10, 14]`.

- `P1`: $CT = 6$, $TT = 6 - 2 = 4$, $WT = 4 - 4 = 0$, $RT = 2 - 2 = 0$
- `P2`: $CT = 14$, $TT = 14 - 10 = 4$, $WT = 4 - 4 = 0$, $RT = 10 - 10 = 0$
- $T_{\text{busy}} = 4 + 4 = 8$, $T_{\text{idle}} = 2 + 4 = 6$, $T_{\text{total}} = 14$
- **Average WT** = $0.00$, **Average TT** = $4.00$, **Average RT** = $0.00$
- **CPU Utilization** = $\frac{8}{14} \times 100\% \approx 57.14\%$
- **Throughput** = $\frac{2}{14} \approx 0.1429$ processes/unit time
- **Context Switches** = $1$ (`P1` → `P2`)
