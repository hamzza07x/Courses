/* Operating System Components: user-space SIMULATIONS of classic kernel algorithms (portable C17, no root, no hardware access).
 * This is NOT a kernel or a bootable OS: it implements the *policies* an OS uses, on small data sets with known textbook answers.
 *   sched   CPU scheduling: FCFS, SJF, Round Robin with Gantt charts and average waiting/turnaround
 *   paging  page replacement: FIFO, LRU, Optimal (and Belady's anomaly)
 *   memory  contiguous allocation: first-fit, best-fit, worst-fit
 *   banker  deadlock avoidance: Banker's safety algorithm
 *   disk    disk-arm scheduling: FCFS, SSTF, SCAN, C-SCAN
 *   all     run everything (default)
 * Usage: ./operating_system_components [sched|paging|memory|banker|disk|all]
 * Each section ends with 'check' lines comparing results with well-known textbook examples (Silberschatz, Operating System Concepts);
 * the C-SCAN figure depends on the counting convention printed next to it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int checks, failed;
static void check(const char *what, double got, double want) { checks++; int ok = got > want - 0.005 && got < want + 0.005; if (!ok) failed++; printf("  check %-46s got %-8.2f expected %-8.2f %s\n", what, got, want, ok ? "OK" : "MISMATCH"); }

/* ============================ CPU scheduling ============================ */
typedef struct { const char *name; int arrival, burst; } Proc;
static void gantt_print(const char *title, const int *timeline, const int *starts, int n, const Proc *p)
{
    printf("  %s Gantt: ", title);
    for (int i = 0; i < n; i++) printf("|%s ", timeline[i] < 0 ? "idle" : p[timeline[i]].name);
    printf("|\n  %*s", (int)strlen(title) + 8, "");
    for (int i = 0; i < n; i++) printf("%-*d", (int)(timeline[i] < 0 ? 5 : strlen(p[timeline[i]].name)) + 2 - 0, starts[i]);
    printf("\n");
}
/* Simulate a non-preemptive policy (policy 0 = FCFS, 1 = SJF) or Round Robin (policy 2, quantum q). Returns average waiting time. */
static double simulate(const Proc *p, int n, int policy, int q, double *avg_turnaround)
{
    int remaining[16], finish[16], done = 0, t = 0, seg = 0; int timeline[128], starts[128];
    int queue[256], qh = 0, qt = 0, in_queue[16] = {0};
    for (int i = 0; i < n; i++) remaining[i] = p[i].burst;
    memset(finish, 0, sizeof finish);
    if (policy == 2) { for (int i = 0; i < n; i++) if (p[i].arrival <= 0) { queue[qt++] = i; in_queue[i] = 1; } }
    while (done < n && seg < 120) {
        int pick = -1;
        if (policy == 2) {
            if (qh == qt) { int next = INT_MAX; for (int i = 0; i < n; i++) if (remaining[i] && p[i].arrival < next) next = p[i].arrival; if (next > t) { timeline[seg] = -1; starts[seg++] = t; t = next; } for (int i = 0; i < n; i++) if (remaining[i] && !in_queue[i] && p[i].arrival <= t) { queue[qt++] = i; in_queue[i] = 1; } if (qh == qt) break; }
            pick = queue[qh++]; in_queue[pick] = 0;
            int run = remaining[pick] < q ? remaining[pick] : q;
            timeline[seg] = pick; starts[seg++] = t; t += run; remaining[pick] -= run;
            for (int i = 0; i < n; i++) if (remaining[i] && !in_queue[i] && i != pick && p[i].arrival <= t) { queue[qt++] = i; in_queue[i] = 1; }
            if (remaining[pick]) { queue[qt++] = pick; in_queue[pick] = 1; } else { finish[pick] = t; done++; }
        } else {
            for (int i = 0; i < n; i++) {
                if (!remaining[i] || p[i].arrival > t) continue;
                if (pick < 0 || (policy == 1 ? p[i].burst < p[pick].burst : p[i].arrival < p[pick].arrival)) pick = i;
            }
            if (pick < 0) { int next = INT_MAX; for (int i = 0; i < n; i++) if (remaining[i] && p[i].arrival < next) next = p[i].arrival; timeline[seg] = -1; starts[seg++] = t; t = next; continue; }
            timeline[seg] = pick; starts[seg++] = t; t += p[pick].burst; remaining[pick] = 0; finish[pick] = t; done++;
        }
    }
    starts[seg] = t;
    gantt_print(policy == 0 ? "FCFS" : policy == 1 ? "SJF " : "RR  ", timeline, starts, seg, p);
    printf("  end at t=%d\n", t);
    double wait = 0, turn = 0;
    for (int i = 0; i < n; i++) { turn += finish[i] - p[i].arrival; wait += finish[i] - p[i].arrival - p[i].burst; }
    *avg_turnaround = turn / n;
    return wait / n;
}
static void run_sched(void)
{
    printf("=== CPU scheduling (P1 burst 24, P2 burst 3, P3 burst 3, all arrive at 0) ===\n");
    Proc p[3] = {{"P1", 0, 24}, {"P2", 0, 3}, {"P3", 0, 3}};
    double ta;
    double w = simulate(p, 3, 0, 0, &ta); printf("  FCFS: average waiting %.2f, turnaround %.2f\n", w, ta); check("FCFS average waiting time", w, 17.0);
    w = simulate(p, 3, 1, 0, &ta);         printf("  SJF : average waiting %.2f, turnaround %.2f\n", w, ta); check("SJF average waiting time", w, 3.0);
    w = simulate(p, 3, 2, 4, &ta);         printf("  RR(q=4): average waiting %.2f, turnaround %.2f\n", w, ta); check("Round Robin q=4 average waiting time", w, 17.0 / 3.0);
    printf("  lesson: FCFS suffers the convoy effect; SJF minimizes average waiting but needs burst predictions and can starve long jobs; RR is fair and responsive but adds context switches.\n");
}

/* ============================ Page replacement ============================ */
static int page_faults(const int *refs, int n, int frames, int policy)      /* 0 = FIFO, 1 = LRU, 2 = OPT */
{
    int mem[16], last_use[16], load_time[16], used = 0, faults = 0;
    for (int i = 0; i < n; i++) {
        int hit = -1; for (int f = 0; f < used; f++) if (mem[f] == refs[i]) hit = f;
        if (hit >= 0) { last_use[hit] = i; continue; }
        faults++;
        if (used < frames) { mem[used] = refs[i]; last_use[used] = load_time[used] = i; used++; continue; }
        int victim = 0;
        if (policy == 0) { for (int f = 1; f < used; f++) if (load_time[f] < load_time[victim]) victim = f; }
        else if (policy == 1) { for (int f = 1; f < used; f++) if (last_use[f] < last_use[victim]) victim = f; }
        else {                                                                  /* evict the page whose next use is farthest in the future */
            int far = -1;
            for (int f = 0; f < used; f++) { int next = n + 1; for (int j = i + 1; j < n; j++) if (refs[j] == mem[f]) { next = j; break; } if (next > far) { far = next; victim = f; } }
        }
        mem[victim] = refs[i]; last_use[victim] = load_time[victim] = i;
    }
    return faults;
}
static void run_paging(void)
{
    printf("\n=== page replacement ===\n");
    const int refs[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    int n = (int)(sizeof refs / sizeof refs[0]);
    printf("  reference string (20 refs), 3 frames: 7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1\n");
    int f = page_faults(refs, n, 3, 0), l = page_faults(refs, n, 3, 1), o = page_faults(refs, n, 3, 2);
    printf("  page faults: FIFO=%d LRU=%d OPT=%d (OPT is the unreachable lower bound: it needs the future)\n", f, l, o);
    check("FIFO faults", f, 15); check("LRU faults", l, 12); check("OPT faults", o, 9);
    const int belady[] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
    int f3 = page_faults(belady, 12, 3, 0), f4 = page_faults(belady, 12, 4, 0);
    printf("  Belady's anomaly with FIFO on 1 2 3 4 1 2 5 1 2 3 4 5: 3 frames -> %d faults, 4 frames -> %d faults (MORE memory, MORE faults)\n", f3, f4);
    check("FIFO faults with 3 frames (Belady)", f3, 9); check("FIFO faults with 4 frames (Belady)", f4, 10);
    check("LRU faults with 4 frames <= with 3 frames (stack algorithm)", page_faults(belady, 12, 4, 1) <= page_faults(belady, 12, 3, 1), 1);
}

/* ============================ Contiguous memory allocation ============================ */
static void run_memory(void)
{
    printf("\n=== contiguous memory allocation (partitions: 100 500 200 300 600 KB; requests: 212 417 112 426 KB) ===\n");
    const int part0[] = {100, 500, 200, 300, 600}, req[] = {212, 417, 112, 426};
    const char *names[] = {"first-fit", "best-fit", "worst-fit"};
    int placed_count[3];
    for (int pol = 0; pol < 3; pol++) {
        int part[5]; memcpy(part, part0, sizeof part); int placed = 0;
        printf("  %-9s:", names[pol]);
        for (int r = 0; r < 4; r++) {
            int pick = -1;
            for (int i = 0; i < 5; i++) {
                if (part[i] < req[r]) continue;
                if (pick < 0 || (pol == 0 ? 0 : pol == 1 ? part[i] < part[pick] : part[i] > part[pick])) { pick = i; if (pol == 0) break; }
            }
            if (pick < 0) printf(" %d->WAIT", req[r]); else { printf(" %d->P%d(%d)", req[r], pick + 1, part[pick]); part[pick] -= req[r]; placed++; }
        }
        int frag = 0; for (int i = 0; i < 5; i++) frag += part[i];
        printf(" | placed %d/4, free left %d KB\n", placed, frag); placed_count[pol] = placed;
    }
    check("first-fit places 3 of 4 requests", placed_count[0], 3); check("best-fit places all 4 requests", placed_count[1], 4); check("worst-fit places 3 of 4 requests", placed_count[2], 3);
    printf("  lesson: allocation policy affects external fragmentation; compaction or paging removes the contiguity requirement (see the Custom Memory Allocator project).\n");
}

/* ============================ Banker's algorithm ============================ */
static void run_banker(void)
{
    printf("\n=== Banker's algorithm (5 processes, 3 resource types A B C) ===\n");
    int alloc[5][3] = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}}, max[5][3] = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}}, avail[3] = {3, 3, 2};
    int need[5][3], work[3], finished[5] = {0}, order[5], cnt = 0;
    for (int i = 0; i < 5; i++) for (int j = 0; j < 3; j++) need[i][j] = max[i][j] - alloc[i][j];
    memcpy(work, avail, sizeof work);
    int progress = 1;
    while (progress && cnt < 5) {
        progress = 0;
        for (int i = 0; i < 5; i++) {
            if (finished[i]) continue;
            int ok = 1; for (int j = 0; j < 3; j++) if (need[i][j] > work[j]) ok = 0;
            if (ok) { for (int j = 0; j < 3; j++) work[j] += alloc[i][j]; finished[i] = 1; order[cnt++] = i; progress = 1; }
        }
    }
    printf("  available = 3 3 2; system is %s", cnt == 5 ? "SAFE, one safe sequence:" : "UNSAFE");
    for (int i = 0; i < cnt; i++) printf(" P%d", order[i]);
    printf("\n");
    check("number of processes in the safe sequence", cnt, 5);
    /* request P1 (1,0,2): grant only if the resulting state is still safe */
    int req[3] = {1, 0, 2}, ok = 1; for (int j = 0; j < 3; j++) if (req[j] > need[1][j] || req[j] > avail[j]) ok = 0;
    printf("  P1 requests (1,0,2): within need and available -> %s (then safety is re-checked before granting)\n", ok ? "yes" : "no");
    check("request (1,0,2) by P1 is feasible", ok, 1);
    printf("  lesson: avoidance needs advance knowledge of maximum demands; most real systems instead prevent (ordering), detect and recover, or ignore deadlock.\n");
}

/* ============================ Disk scheduling ============================ */
static int cmp_int(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static void run_disk(void)
{
    printf("\n=== disk-arm scheduling (cylinders 0-199, head at 53, queue 98 183 37 122 14 124 65 67) ===\n");
    int q[8] = {98, 183, 37, 122, 14, 124, 65, 67}, head = 53, n = 8, total, pos;
    total = 0; pos = head; for (int i = 0; i < n; i++) { total += abs(q[i] - pos); pos = q[i]; }
    printf("  FCFS  total head movement = %d\n", total); check("FCFS head movement", total, 640);
    int done[8] = {0}; total = 0; pos = head;
    for (int k = 0; k < n; k++) { int best = -1; for (int i = 0; i < n; i++) if (!done[i] && (best < 0 || abs(q[i] - pos) < abs(q[best] - pos))) best = i; total += abs(q[best] - pos); pos = q[best]; done[best] = 1; }
    printf("  SSTF  total head movement = %d (greedy; can starve far requests)\n", total); check("SSTF head movement", total, 236);
    int s[8]; memcpy(s, q, sizeof s); qsort(s, n, sizeof s[0], cmp_int);
    int below = 0; while (below < n && s[below] < head) below++;
    total = head - 0 + (s[n - 1] - 0);                                                 /* go down to cylinder 0, reverse, go up to the highest request */
    printf("  SCAN (elevator, moving toward 0 first) total = %d\n", total); check("SCAN head movement", total, 236);
    total = (199 - head) + 199 + s[below - 1];                                         /* up to the end, jump to 0, then up to the highest request below the head */
    printf("  C-SCAN (moving up, return jump counted) total = %d\n", total); check("C-SCAN head movement", total, 382);
    printf("  lesson: on spinning disks seek time dominates; SSDs have no arm, so schedulers there (e.g. none/mq-deadline) care about queue depth, not cylinders.\n");
}

int main(int argc, char *argv[])
{
    const char *which = argc > 1 ? argv[1] : "all";
    int all = strcmp(which, "all") == 0, any = 0;
    if (all || strcmp(which, "sched") == 0) { run_sched(); any = 1; }
    if (all || strcmp(which, "paging") == 0) { run_paging(); any = 1; }
    if (all || strcmp(which, "memory") == 0) { run_memory(); any = 1; }
    if (all || strcmp(which, "banker") == 0) { run_banker(); any = 1; }
    if (all || strcmp(which, "disk") == 0) { run_disk(); any = 1; }
    if (!any) { fprintf(stderr, "usage: %s [sched|paging|memory|banker|disk|all]\n", argv[0]); return 2; }
    printf("\n%d textbook checks, %d mismatch(es)\n", checks, failed);
    return failed ? 1 : 0;
}
