# Sample Program Output

The output below was captured directly from executing `build/processlab.exe` on the standard five-process sample workload (`P1..P5`, Round Robin quantum `Q=2`).

## 1. Empty Workload Guard & Loading Sample Workload

```text
Enter choice: 4

[Error] No processes in workload. Use option 1 or 2 first.

Enter choice: 2
[OK] Loaded standard sample workload (5 processes).

--- Current Workload (5 processes) ---
ID    Name       Arrival   Burst  Priority  State      
-------------------------------------------------------
1     P1               0       7         2  NEW        
2     P2               2       4         1  NEW        
3     P3               4       1         3  NEW        
4     P4               5       4         2  NEW        
5     P5               6       6         4  NEW        
-------------------------------------------------------
(Lower numeric priority value = higher priority)
```

## 2. FCFS Scheduling

```text
--- Gantt Chart: First Come First Served (FCFS) ---
+-----------+--------+------+--------+----------+
|    P1     |   P2   |  P3  |   P4   |    P5    |
+-----------+--------+------+--------+----------+
0           7        11     12       16         22

--- Process Statistics: First Come First Served (FCFS) ---
ID   Name     Arrival  Burst  Priority  Completion  Waiting  Turnaround  Response
---------------------------------------------------------------------------------
1    P1             0      7         2           7        0           7         0
2    P2             2      4         1          11        5           9         5
3    P3             4      1         3          12        7           8         7
4    P4             5      4         2          16        7          11         7
5    P5             6      6         4          22       10          16        10
---------------------------------------------------------------------------------

Performance Summary (First Come First Served (FCFS)):
  Average Waiting Time    : 5.80 units
  Average Turnaround Time : 10.20 units
  Average Response Time   : 5.80 units
  CPU Utilization         : 100.00%
  Throughput              : 0.2273 processes/unit time
  Total Simulation Time   : 22 units
  CPU Busy / Idle Time    : 22 / 0 units
  Context Switches        : 4
```

## 3. SJF Scheduling (Non-Preemptive)

```text
--- Gantt Chart: Shortest Job First (SJF) ---
+-----------+------+--------+--------+----------+
|    P1     |  P3  |   P2   |   P4   |    P5    |
+-----------+------+--------+--------+----------+
0           7      8        12       16         22

--- Process Statistics: Shortest Job First (SJF) ---
ID   Name     Arrival  Burst  Priority  Completion  Waiting  Turnaround  Response
---------------------------------------------------------------------------------
1    P1             0      7         2           7        0           7         0
2    P2             2      4         1          12        6          10         6
3    P3             4      1         3           8        3           4         3
4    P4             5      4         2          16        7          11         7
5    P5             6      6         4          22       10          16        10
---------------------------------------------------------------------------------

Performance Summary (Shortest Job First (SJF)):
  Average Waiting Time    : 5.20 units
  Average Turnaround Time : 9.60 units
  Average Response Time   : 5.20 units
  CPU Utilization         : 100.00%
  Throughput              : 0.2273 processes/unit time
  Total Simulation Time   : 22 units
  CPU Busy / Idle Time    : 22 / 0 units
  Context Switches        : 4
```

## 4. SRTF Scheduling (Preemptive)

```text
--- Gantt Chart: Shortest Remaining Time First (SRTF) ---
+------+------+------+------+--------+---------+----------+
| P1*  | P2*  |  P3  |  P2  |   P4   |   P1    |    P5    |
+------+------+------+------+--------+---------+----------+
0      2      4      5      7        11        16         22
Preemption events (*): P1 at t=2, P2 at t=4

--- Process Statistics: Shortest Remaining Time First (SRTF) ---
ID   Name     Arrival  Burst  Priority  Completion  Waiting  Turnaround  Response
---------------------------------------------------------------------------------
1    P1             0      7         2          16        9          16         0
2    P2             2      4         1           7        1           5         0
3    P3             4      1         3           5        0           1         0
4    P4             5      4         2          11        2           6         2
5    P5             6      6         4          22       10          16        10
---------------------------------------------------------------------------------

Performance Summary (Shortest Remaining Time First (SRTF)):
  Average Waiting Time    : 4.40 units
  Average Turnaround Time : 8.80 units
  Average Response Time   : 2.40 units
  CPU Utilization         : 100.00%
  Throughput              : 0.2273 processes/unit time
  Total Simulation Time   : 22 units
  CPU Busy / Idle Time    : 22 / 0 units
  Context Switches        : 6
```

## 5. Round Robin Scheduling (Q = 2)

```text
--- Gantt Chart: Round Robin (RR, Q=2) ---
+------+------+------+------+------+------+------+------+------+------+------+------+
| P1*  | P2*  | P1*  |  P3  |  P2  | P4*  | P5*  | P1*  |  P4  | P5*  |  P1  |  P5  |
+------+------+------+------+------+------+------+------+------+------+------+------+
0      2      4      6      7      9      11     13     15     17     19     20     22
Preemption events (*): P1 at t=2, P2 at t=4, P1 at t=6, P4 at t=11, P5 at t=13, P1 at t=15, P5 at t=19

--- Process Statistics: Round Robin (RR, Q=2) ---
ID   Name     Arrival  Burst  Priority  Completion  Waiting  Turnaround  Response
---------------------------------------------------------------------------------
1    P1             0      7         2          20       13          20         0
2    P2             2      4         1           9        3           7         0
3    P3             4      1         3           7        2           3         2
4    P4             5      4         2          17        8          12         4
5    P5             6      6         4          22       10          16         5
---------------------------------------------------------------------------------

Performance Summary (Round Robin (RR, Q=2)):
  Average Waiting Time    : 7.20 units
  Average Turnaround Time : 11.60 units
  Average Response Time   : 2.20 units
  CPU Utilization         : 100.00%
  Throughput              : 0.2273 processes/unit time
  Total Simulation Time   : 22 units
  CPU Busy / Idle Time    : 22 / 0 units
  Context Switches        : 11
```

## 6. Priority Scheduling (Non-Preemptive)

```text
--- Gantt Chart: Priority Scheduling (Non-Preemptive) ---
+-----------+--------+--------+------+----------+
|    P1     |   P2   |   P4   |  P3  |    P5    |
+-----------+--------+--------+------+----------+
0           7        11       15     16         22

--- Process Statistics: Priority Scheduling (Non-Preemptive) ---
ID   Name     Arrival  Burst  Priority  Completion  Waiting  Turnaround  Response
---------------------------------------------------------------------------------
1    P1             0      7         2           7        0           7         0
2    P2             2      4         1          11        5           9         5
3    P3             4      1         3          16       11          12        11
4    P4             5      4         2          15        6          10         6
5    P5             6      6         4          22       10          16        10
---------------------------------------------------------------------------------

Performance Summary (Priority Scheduling (Non-Preemptive)):
  Average Waiting Time    : 6.40 units
  Average Turnaround Time : 10.80 units
  Average Response Time   : 6.40 units
  CPU Utilization         : 100.00%
  Throughput              : 0.2273 processes/unit time
  Total Simulation Time   : 22 units
  CPU Busy / Idle Time    : 22 / 0 units
  Context Switches        : 4
```

## 7. Algorithm Performance Comparison

```text
=========================================================================================
                          ALGORITHM PERFORMANCE COMPARISON
=========================================================================================
Algorithm        Avg Wait  Avg Turn.  Avg Resp.  CPU Util%  Throughput  Makespan Switches
-----------------------------------------------------------------------------------------
FCFS                 5.80      10.20       5.80    100.00%      0.2273        22        4
SJF                  5.20       9.60       5.20    100.00%      0.2273        22        4
SRTF                 4.40       8.80       2.40    100.00%      0.2273        22        6
RR(Q=2)              7.20      11.60       2.20    100.00%      0.2273        22       11
Priority             6.40      10.80       6.40    100.00%      0.2273        22        4
-----------------------------------------------------------------------------------------
Note: Optimal scheduling depends on workload characteristics; no algorithm is universally best.
```

## 8. Exported CSV (`reports/sample_report.csv`)

```csv
Algorithm,ProcessID,ProcessName,ArrivalTime,BurstTime,Priority,CompletionTime,WaitingTime,TurnaroundTime,ResponseTime
First Come First Served (FCFS),1,P1,0,7,2,7,0,7,0
First Come First Served (FCFS),2,P2,2,4,1,11,5,9,5
First Come First Served (FCFS),3,P3,4,1,3,12,7,8,7
First Come First Served (FCFS),4,P4,5,4,2,16,7,11,7
First Come First Served (FCFS),5,P5,6,6,4,22,10,16,10
...
Summary
Algorithm,AverageWaitingTime,AverageTurnaroundTime,AverageResponseTime,CPUUtilizationPercent,Throughput,TotalExecutionTime,CPUBusyTime,CPUIdleTime,ContextSwitches
First Come First Served (FCFS),5.8000,10.2000,5.8000,100.0000,0.2273,22,22,0,4
Shortest Job First (SJF),5.2000,9.6000,5.2000,100.0000,0.2273,22,22,0,4
Shortest Remaining Time First (SRTF),4.4000,8.8000,2.4000,100.0000,0.2273,22,22,0,6
"Round Robin (RR, Q=2)",7.2000,11.6000,2.2000,100.0000,0.2273,22,22,0,11
Priority Scheduling (Non-Preemptive),6.4000,10.8000,6.4000,100.0000,0.2273,22,22,0,4
```

## 9. Automated Test Results

```text
All FCFS tests passed.
All SJF tests passed.
All SRTF tests passed.
All Round Robin tests passed.
All Priority Scheduling tests passed.
All Metrics tests passed.
```
