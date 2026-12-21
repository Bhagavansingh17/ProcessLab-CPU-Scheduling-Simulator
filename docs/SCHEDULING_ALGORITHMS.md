# CPU Scheduling Algorithms

This document explains all five algorithms implemented in ProcessLab, including pseudocode, deterministic tie-breaking rules, time complexity, and worked traces on the standard sample workload:

| Process | Arrival Time | Burst Time | Priority (smaller = higher) |
|---|---:|---:|---:|
| P1 | 0 | 7 | 2 |
| P2 | 2 | 4 | 1 |
| P3 | 4 | 1 | 3 |
| P4 | 5 | 4 | 2 |
| P5 | 6 | 6 | 4 |

> **Important Note**: Different workloads produce different results. No single CPU scheduling algorithm is universally optimal across waiting time, turnaround time, response time, fairness, and context-switch overhead.

---

## 1. First Come First Served (FCFS)

- **Type**: Non-preemptive
- **Selection Rule**: Earliest arrival time; ties broken by smaller process ID.
- **Time Complexity**: $O(n \log n)$ (dominated by sorting arrivals).

### Pseudocode
```text
sort processes by (arrivalTime, id)
currentTime = 0
for each proc in processes:
    if currentTime < proc.arrivalTime:
        emit IDLE [currentTime, proc.arrivalTime]
        currentTime = proc.arrivalTime
    run proc for proc.burstTime
    currentTime += proc.burstTime
    emit proc [start, currentTime]
```

### Worked Trace (Sample Workload)
- `P1 [0, 7]` → CT=7, TT=7, WT=0, RT=0
- `P2 [7, 11]` → CT=11, TT=9, WT=5, RT=5
- `P3 [11, 12]` → CT=12, TT=8, WT=7, RT=7
- `P4 [12, 16]` → CT=16, TT=11, WT=7, RT=7
- `P5 [16, 22]` → CT=22, TT=16, WT=10, RT=10
- **Averages**: WT = **5.80**, TT = **10.20**, RT = **5.80**

---

## 2. Shortest Job First (SJF)

- **Type**: Non-preemptive
- **Selection Rule**: Among arrived ready processes, choose the smallest burst time; ties broken by `(arrivalTime, id)`.
- **Time Complexity**: $O(n \log n)$ using a min-heap (`std::priority_queue`).

### Pseudocode
```text
sort processes by (arrivalTime, id)
minHeap ordered by (burstTime, arrivalTime, id)
currentTime = 0, completed = 0
while completed < n:
    enqueue all processes with arrivalTime <= currentTime into minHeap
    if minHeap is empty:
        emit IDLE [currentTime, nextArrivalTime]
        currentTime = nextArrivalTime
        continue
    proc = minHeap.pop()
    run proc to completion
    currentTime += proc.burstTime
    completed += 1
```

### Worked Trace (Sample Workload)
- `t=0`: Only `P1` arrived → `P1 [0, 7]`
- `t=7`: Ready = `{P2(4), P3(1), P4(4), P5(6)}` → `P3 [7, 8]`
- `t=8`: Ready = `{P2(4), P4(4), P5(6)}` → `P2 [8, 12]` (earlier arrival wins tie)
- `t=12`: Ready = `{P4(4), P5(6)}` → `P4 [12, 16]`
- `t=16`: Ready = `{P5(6)}` → `P5 [16, 22]`
- **Averages**: WT = **5.20**, TT = **9.60**, RT = **5.20**

---

## 3. Shortest Remaining Time First (SRTF)

- **Type**: Preemptive
- **Selection Rule**: Always run the arrived process with the smallest remaining burst time. A newly arriving process preempts the running process only if its remaining time is **strictly shorter** (preventing unnecessary context switches on ties). Ties in the ready queue are broken by `(arrivalTime, id)`.
- **Time Complexity**: $O(n \log n)$ using an event-driven min-heap (advances directly to the next arrival or completion event rather than ticking one unit at a time).

### Pseudocode
```text
sort processes by (arrivalTime, id)
minHeap ordered by (remainingTime, arrivalTime, id)
currentTime = 0, completed = 0, active = none
while completed < n:
    enqueue all processes with arrivalTime <= currentTime
    if active is none:
        if minHeap is empty:
            emit IDLE [currentTime, nextArrivalTime]
            currentTime = nextArrivalTime
            continue
        active = minHeap.pop()
    else if minHeap not empty and minHeap.top().remainingTime < active.remainingTime:
        mark last timeline segment preempted
        minHeap.push(active)
        active = minHeap.pop()
    nextEvent = min(currentTime + active.remainingTime, nextArrivalTime)
    run active for (nextEvent - currentTime)
    currentTime = nextEvent
    if active completed:
        completed += 1
        active = none
```

### Worked Trace (Sample Workload)
- `P1 [0, 2]*` (rem=5; `P2` arrives with burst 4 < 5 → preempts)
- `P2 [2, 4]*` (rem=2; `P3` arrives with burst 1 < 2 → preempts)
- `P3 [4, 5]` (completes)
- `P2 [5, 7]` (completes; `P5` arrives at `t=6` with 6, does not preempt)
- `P4 [7, 11]` (completes)
- `P1 [11, 16]` (completes)
- `P5 [16, 22]` (completes)
- **Averages**: WT = **4.40**, TT = **8.80**, RT = **2.40**

---

## 4. Round Robin (RR)

- **Type**: Preemptive (time-quantum based)
- **Selection Rule**: FIFO ready queue; each dispatched process runs for at most `timeQuantum` units.
- **Arrival Ordering Rule**: At the end of a slice, newly arrived processes with `arrivalTime <= currentTime` are enqueued **before** the preempted process is pushed to the back of the queue.
- **Time Complexity**: $O(n \log n + S)$ where $S$ is the total number of quantum slices executed ($\le \lceil \sum B_i / Q \rceil$).

### Worked Trace (Sample Workload, Q = 2)
- `P1 [0, 2]*` → `P2` arrives at 2 → queue `[P2, P1]`
- `P2 [2, 4]*` → `P3` arrives at 4 → queue `[P1, P3, P2]`
- `P1 [4, 6]*` → `P4(5), P5(6)` arrive → queue `[P3, P2, P4, P5, P1]`
- `P3 [6, 7]` (done), `P2 [7, 9]` (done), `P4 [9, 11]*`, `P5 [11, 13]*`
- `P1 [13, 15]*`, `P4 [15, 17]` (done), `P5 [17, 19]*`, `P1 [19, 20]` (done), `P5 [20, 22]` (done)
- **Averages**: WT = **7.20**, TT = **11.60**, RT = **2.20**

---

## 5. Priority Scheduling

- **Type**: Non-preemptive
- **Selection Rule**: Among arrived ready processes, choose the smallest numeric `priority` value (higher priority). Ties are broken deterministically by `(arrivalTime, id)`.
- **Time Complexity**: $O(n \log n)$ using a min-heap (`std::priority_queue`).

### Worked Trace (Sample Workload)
- `t=0`: Only `P1` arrived → `P1 [0, 7]`
- `t=7`: Ready = `{P2(prio 1), P4(prio 2), P3(prio 3), P5(prio 4)}`
- Order: `P1 [0, 7]`, `P2 [7, 11]`, `P4 [11, 15]`, `P3 [15, 16]`, `P5 [16, 22]`
- **Averages**: WT = **6.40**, TT = **10.80**, RT = **6.40**
