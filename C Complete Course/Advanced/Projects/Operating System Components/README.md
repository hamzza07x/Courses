# Operating System Components

> **Level:** Advanced | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

User-space **simulations** of five classic kernel policies, each checked against the well-known textbook answers: CPU scheduling (FCFS, SJF, Round Robin), page replacement (FIFO, LRU, Optimal, Belady's anomaly), contiguous memory allocation (first/best/worst-fit), the Banker's deadlock-avoidance algorithm and disk-arm scheduling (FCFS, SSTF, SCAN, C-SCAN).

## 2. Requirements

- One subcommand per component: `sched`, `paging`, `memory`, `banker`, `disk`, or `all`.
- Print enough detail (Gantt chart, fault counts, placements, safe sequence, head movement) to follow the algorithm.
- Verify every result against a known value and exit non-zero on a mismatch.
- Pure C17, no OS-specific code, no root privileges.

## 3. Concepts Demonstrated

- Process scheduling policies and their metrics: waiting and turnaround time (Module 25)
- Virtual memory: page replacement and the FIFO anomaly (Module 21)
- Memory allocation policies and external fragmentation (Modules 13, 21)
- Deadlock avoidance with safe states (Modules 25-26)
- Arrays, structs, loops and careful indexing (Modules 7-14)
- Self-checking programs (Module 28)

## 4. Files

- `main.c`

## 5. Architecture / Design

Each component is one function with a data set from the standard textbook (Silberschatz, *Operating System Concepts*): FCFS/SJF/RR use P1=24, P2=3, P3=3 (average waits 17, 3, 5.67); the 20-reference string gives 15/12/9 faults for FIFO/LRU/OPT and the 12-reference string shows 9 faults with 3 frames but **10 with 4** for FIFO; the partition example (100, 500, 200, 300, 600 KB) shows how first-fit and worst-fit leave the 426 KB request waiting while best-fit places all four; the Banker's example finds the safe sequence P1 P3 P4 P0 P2; the disk queue 98 183 37 122 14 124 65 67 with the head at 53 gives 640 (FCFS), 236 (SSTF), 236 (SCAN toward 0). The C-SCAN value (382) follows the convention printed with it (the return jump is counted), which varies between books. Page replacement tracks load time and last use per frame; OPT scans the future of the reference string.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o operating_system_components
./operating_system_components 
```

## 7. Sample Execution


```text
=== CPU scheduling (P1 burst 24, P2 burst 3, P3 burst 3, all arrive at 0) ===
  FCFS Gantt: |P1 |P2 |P3 |
              0   24  27  
  end at t=30
  FCFS: average waiting 17.00, turnaround 27.00
  check FCFS average waiting time                      got 17.00    expected 17.00    OK
  SJF  Gantt: |P2 |P3 |P1 |
              0   3   6   
  end at t=30
  SJF : average waiting 3.00, turnaround 13.00
  check SJF average waiting time                       got 3.00     expected 3.00     OK
  RR   Gantt: |P1 |P2 |P3 |P1 |P1 |P1 |P1 |P1 |
              0   4   7   10  14  18  22  26  
  end at t=30
  RR(q=4): average waiting 5.67, turnaround 15.67
  check Round Robin q=4 average waiting time           got 5.67     expected 5.67     OK
  lesson: FCFS suffers the convoy effect; SJF minimizes average waiting but needs burst predictions and can starve long jobs; RR is fair and responsive but adds context switches.

=== page replacement ===
  reference string (20 refs), 3 frames: 7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1
  page faults: FIFO=15 LRU=12 OPT=9 (OPT is the unreachable lower bound: it needs the future)
  check FIFO faults                                    got 15.00    expected 15.00    OK
  check LRU faults                                     got 12.00    expected 12.00    OK
  check OPT faults                                     got 9.00     expected 9.00     OK
  Belady's anomaly with FIFO on 1 2 3 4 1 2 5 1 2 3 4 5: 3 frames -> 9 faults, 4 frames -> 10 faults (MORE memory, MORE faults)
  check FIFO faults with 3 frames (Belady)             got 9.00     expected 9.00     OK
  check FIFO faults with 4 frames (Belady)             got 10.00    expected 10.00    OK
  check LRU faults with 4 frames <= with 3 frames (stack algorithm) got 1.00     expected 1.00     OK

=== contiguous memory allocation (partitions: 100 500 200 300 600 KB; requests: 212 417 112 426 KB) ===
  first-fit: 212->P2(500) 417->P5(600) 112->P2(288) 426->WAIT | placed 3/4, free left 959 KB
  best-fit : 212->P4(300) 417->P2(500) 112->P3(200) 426->P5(600) | placed 4/4, free left 533 KB
  worst-fit: 212->P5(600) 417->P2(500) 112->P5(388) 426->WAIT | placed 3/4, free left 959 KB
  check first-fit places 3 of 4 requests               got 3.00     expected 3.00     OK
  check best-fit places all 4 requests                 got 4.00     expected 4.00     OK
  check worst-fit places 3 of 4 requests               got 3.00     expected 3.00     OK
  lesson: allocation policy affects external fragmentation; compaction or paging removes the contiguity requirement (see the Custom Memory Allocator project).

=== Banker's algorithm (5 processes, 3 resource types A B C) ===
  available = 3 3 2; system is SAFE, one safe sequence: P1 P3 P4 P0 P2
  check number of processes in the safe sequence       got 5.00     expected 5.00     OK
  P1 requests (1,0,2): within need and available -> yes (then safety is re-checked before granting)
  check request (1,0,2) by P1 is feasible              got 1.00     expected 1.00     OK
  lesson: avoidance needs advance knowledge of maximum demands; most real systems instead prevent (ordering), detect and recover, or ignore deadlock.

=== disk-arm scheduling (cylinders 0-199, head at 53, queue 98 183 37 122 14 124 65 67) ===
  FCFS  total head movement = 640
  check FCFS head movement                             got 640.00   expected 640.00   OK
  SSTF  total head movement = 236 (greedy; can starve far requests)
  check SSTF head movement                             got 236.00   expected 236.00   OK
  SCAN (elevator, moving toward 0 first) total = 236
  check SCAN head movement                             got 236.00   expected 236.00   OK
  C-SCAN (moving up, return jump counted) total = 382
  check C-SCAN head movement                           got 382.00   expected 382.00   OK
  lesson: on spinning disks seek time dominates; SSDs have no arm, so schedulers there (e.g. none/mq-deadline) care about queue depth, not cylinders.

18 textbook checks, 0 mismatch(es)
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Every `check` line compares a computed number with the expected one and the program returns 1 if any differs; it is run under ASan/UBSan. Inputs are compile-time constants, so no user input needs validating; array bounds are fixed by the data sets.

## 9. Possible Improvements

- Preemptive SRTF and priority scheduling with aging; multi-level feedback queues; compute response time.
- Clock (second-chance) and LFU page replacement; a working-set simulator.
- Buddy allocation and paging with a TLB model.
- Deadlock detection (resource-allocation graph) and the full resource-request algorithm of Banker's.
- Read process/request data from a file or standard input; export Gantt charts to SVG.

**This is a set of simulations, not an operating system.** Writing a real kernel (boot loader, interrupts, MMU, drivers) needs an emulator such as QEMU and freestanding C with a cross-compiler: see 'What To Do Next' for resources.