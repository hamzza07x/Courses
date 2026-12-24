# Module 26: Multithreading and Concurrency

> **Level:** Advanced | **C standard used:** C17 + POSIX threads | **Platform:** **Linux / POSIX only.** On Windows use WSL (Windows Subsystem for Linux) or a Linux VM; plain MinGW GCC does not provide this POSIX API.

## 1. Introduction

Multithreading is easy to start and hard to get right. This module develops the vocabulary (concurrency, parallelism, critical sections, data races, thread safety), the standard synchronization tools and the classic problems (producer-consumer, readers-writers, dining philosophers), and finishes with the C11 memory model and atomic operations. All demos print deterministic results.

## 2. Learning Objectives

By the end of this module you will be able to:

- Distinguish concurrent and parallel execution and describe the thread lifecycle.
- Protect critical sections with mutexes, read-write locks, semaphores and condition variables.
- Solve producer-consumer, readers-writers and dining-philosophers problems correctly.
- Define thread safety and detect data races (ThreadSanitizer).
- Use C11 atomics and choose appropriate memory orderings.

## 3. Prerequisites

Module 25 (threads and synchronization basics), Module 22 (atomics).

## 4. Detailed Conceptual Explanation

### 4.1. Concurrent vs parallel execution

**Concurrency** is about structure: several tasks making progress in overlapping time periods, possibly interleaved on one core. **Parallelism** is about execution: tasks literally running at the same moment on multiple cores. Concurrency problems (races, deadlocks) exist even on one core; parallelism adds hardware effects (caches, reordering). Amdahl's law: the serial fraction limits speed-up.

### 4.2. Thread lifecycle

A thread is *created* (`pthread_create`), becomes *ready*, is *running* on a CPU, may be *blocked* (waiting for a lock, I/O, condition or sleep) and finally *terminated* (returns from its start routine, `pthread_exit`, or the process ends). A terminated joinable thread holds its resources until `pthread_join`; a *detached* thread releases them itself. `_Thread_local` (C11) gives each thread its own copy of a variable.

### 4.3. Thread synchronization

Mechanisms that order or exclude concurrent accesses: mutexes, read-write locks, semaphores, condition variables, barriers, atomics. Principle: **every shared mutable object is protected by exactly one clear mechanism**, and immutable or thread-local data needs none.

### 4.4. Critical sections

A **critical section** is code that touches shared state and must not run in two threads at once. Keep it **short** (no I/O, no blocking calls, no callbacks into unknown code) to avoid contention and deadlock. Encapsulate the lock with the data it protects (`SafeCounter`).

### 4.5. Mutex locking

`pthread_mutex_lock/unlock` give mutual exclusion; `trylock` doesn't block; `PTHREAD_MUTEX_RECURSIVE` and error-checking mutex types exist. Rules: lock/unlock in the same thread, never unlock a mutex you don't hold, unlock on every path (including errors), never lock the same normal mutex twice in one thread, keep a global lock order. Check return values.

### 4.6. Read-write locks

`pthread_rwlock_t` allows **many readers or one writer**: `rdlock` for concurrent reads, `wrlock` for exclusive writes. Worthwhile when reads dominate and the critical section is long enough to outweigh the lock's higher overhead. Beware starvation policies (reader- vs writer-preference).

### 4.7. Semaphores

A counting `sem_t` holds a non-negative value: `sem_wait` decrements (blocks at 0), `sem_post` increments (wakes a waiter). Use it to bound concurrency (a pool of N connections, as in the demo), to signal events between threads, or to count items in a buffer. A binary semaphore resembles a mutex but has **no owner** (any thread may post).

### 4.8. Condition variables

Let a thread sleep until a predicate on shared state holds. Pattern: `lock; while (!predicate) pthread_cond_wait(&cv, &m); ...use state...; unlock;` and the signaling side changes the state **while holding the mutex** then `pthread_cond_signal/broadcast`. The `while` is mandatory (spurious wakeups, stolen wakeups).

### 4.9. Producer-consumer problem

Producers insert items into a bounded buffer; consumers remove them. Requirements: no insert when full, no remove when empty, mutual exclusion on the buffer, no lost or duplicated items, clean termination. Solution (demo): mutex + two condition variables `not_full`/`not_empty` (or two counting semaphores plus a mutex). The test checks the sum of consumed items equals the expected sum.

### 4.10. Readers-writers problem

Many readers may read concurrently, but a writer needs exclusive access. Solutions: `pthread_rwlock_t`, or mutex + reader count. First/second variants differ in who can starve. The demo verifies that readers never observe the writer's intermediate (odd) state.

### 4.11. Dining philosophers problem

Five philosophers share five forks and each needs two to eat: the naive 'take left then right' lets everyone hold one fork and wait forever (deadlock). Fixes: **resource ordering** (always take the lower-numbered fork first, as in the demo), limit diners to N-1 with a semaphore, or an arbitrator. It illustrates deadlock, starvation and the value of lock ordering.

### 4.12. Thread safety

A function or data structure is **thread-safe** if it behaves correctly when called concurrently. Techniques: no shared mutable state (pure functions, `const`), thread-local storage, immutable data, confinement to one thread, locking, atomics. Non-reentrant APIs to avoid: `strtok` (use `strtok_r`), `localtime` (`localtime_r`), `rand` (`rand_r`/own generator), `strerror` (`strerror_r`), `asctime`, `gethostbyname`. Document each API's guarantee.

### 4.13. Data races

Two threads access the same non-atomic object, at least one writes, with no happens-before ordering: **undefined behavior** (not merely a wrong value; the compiler may reorder, cache or delete accesses). Typical symptoms: lost updates, torn values, hangs, and bugs that vanish when debugging. Detect with ThreadSanitizer: `gcc -g -fsanitize=thread`, Helgrind (`valgrind --tool=helgrind`); fix by synchronization or atomics. `volatile` does not fix races.

### 4.14. Memory ordering

Compilers and CPUs reorder memory operations. The C11 memory model defines when one thread's writes become visible to another via **happens-before**. Orderings: `memory_order_relaxed` (atomicity only, no ordering: fine for counters), `acquire`/`release` (a release store *publishes* all earlier writes; an acquire load that sees it observes them: the message-passing pattern in the demo), `acq_rel` for read-modify-write, `seq_cst` (default: one global order, simplest, slightly slower). Mutex lock/unlock provide acquire/release automatically.

### 4.15. C11 atomic operations

`<stdatomic.h>`: `atomic_int`, `_Atomic T`, `atomic_load/store`, `atomic_fetch_add/sub/and/or/xor`, `atomic_exchange`, `atomic_compare_exchange_weak/strong` (CAS; the weak form may fail spuriously so use it in a loop), `atomic_flag` (guaranteed lock-free test-and-set: a spinlock). Atomics are lock-free only if `atomic_is_lock_free` says so. They are the foundation of lock-free data structures: powerful, subtle (ABA problem), use only with a clear reason.

## 5. Syntax and Rules

```c
pthread_mutex_lock(&m);  /* critical section */  pthread_mutex_unlock(&m);
pthread_rwlock_rdlock(&rw);  pthread_rwlock_wrlock(&rw);  pthread_rwlock_unlock(&rw);
sem_init(&s, 0, N);  sem_wait(&s);  sem_post(&s);
while (!cond) pthread_cond_wait(&cv, &m);   pthread_cond_signal(&cv);
atomic_int n; atomic_fetch_add_explicit(&n, 1, memory_order_relaxed);
atomic_store_explicit(&ready, 1, memory_order_release);   atomic_load_explicit(&ready, memory_order_acquire);
```
Build: `gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic file.c -o prog -pthread`. Race check: add `-g -fsanitize=thread`.

## 6. Practical Examples

```c
/* the standard condition-variable consumer */
pthread_mutex_lock(&m);
while (count == 0) pthread_cond_wait(&not_empty, &m);
int v = take();
pthread_cond_signal(&not_full);
pthread_mutex_unlock(&m);
```

## 7. Source Code Explanation

The file [`multithreading_and_concurrency.c`](multithreading_and_concurrency.c) is the runnable companion to this README.

`demo_lifecycle` returns a value from a joinable thread, starts a detached thread and shows `_Thread_local`. `demo_mutex` compares a mutex-protected `SafeCounter` with a relaxed atomic counter. `demo_rwlock` runs 3 readers and 1 writer and asserts readers never see an odd value. `demo_semaphore` limits 6 threads to 2 slots. `demo_producer_consumer` moves 2000 items through a 4-slot buffer and verifies the checksum. `demo_philosophers` uses ordered fork acquisition. `demo_memory_order` shows release/acquire message passing, a CAS loop and an `atomic_flag` spinlock.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic multithreading_and_concurrency.c -o multithreading_and_concurrency -pthread
./multithreading_and_concurrency
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g multithreading_and_concurrency.c -o multithreading_and_concurrency -pthread
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined multithreading_and_concurrency.c -o multithreading_and_concurrency_san -pthread
./multithreading_and_concurrency_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `multithreading_and_concurrency.exe`; run it as `./multithreading_and_concurrency.exe` (or `multithreading_and_concurrency.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== concurrent vs parallel, thread lifecycle ===
concurrent = tasks overlap in time (possibly on 1 core, interleaved); parallel = tasks run at the same instant on several cores. CPUs online: >= 1.
joinable thread returned 144 (12*12); lifecycle: created -> ready -> running <-> blocked -> terminated -> joined/detached
detached thread set the flag (cannot be joined; its resources are freed automatically)
_Thread_local: main's copy is still 0 after the thread set its own to 99

=== critical sections, mutex locking, data races ===
mutex-protected critical section: 4 threads x 50000 = 200000
atomic counter (no lock, relaxed ordering is enough for a pure counter): 200000
a DATA RACE = two threads access one object, at least one writes, no synchronization: undefined behavior in C11, not just 'wrong counts'.
thread-safe means correct under concurrent calls: avoid hidden static state (strtok -> strtok_r, localtime -> localtime_r), protect shared data.

=== read-write lock / readers-writers problem ===
writer made 4000 increments; readers saw an inconsistent (odd) value 0 times (must be 0: writers are exclusive)
rwlock: many readers OR one writer. Policy matters: reader-preference can starve writers, writer-preference can starve readers.

=== counting semaphore (pool of 2 slots, 6 threads) ===
never more than 2 threads inside at once: yes (the maximum observed depends on scheduling, but is never above 2)

=== producer-consumer (bounded buffer of 4, 2 producers, 2 consumers) ===
consumed 2000 items, sum 11001000, expected sum 11001000 -> no item lost or duplicated

=== dining philosophers ===
total meals = 1000 (expected 1000), no deadlock. A circular wait (everyone grabs left first) could deadlock; a global lock order breaks the cycle.

=== memory ordering and C11 atomics ===
release/acquire: consumer saw payload 12345 after observing ready=1 (relaxed ordering would NOT guarantee this)
compare-and-swap loop turned 10 into 30; orderings: relaxed (atomicity only) < acquire/release (pairwise) < seq_cst (default, one global order)
atomic_flag spinlock: first acquire succeeds, second acquire fails while held
```

## 10. Common Mistakes

**1. `if` instead of `while` around `cond_wait`**  
Spurious wakeups corrupt logic.

**2. Locking order inconsistencies**  
Deadlock; document an order.

**3. Holding a lock while doing I/O or calling callbacks**  
Contention and deadlock.

**4. Assuming `volatile` makes data thread-safe**  
It doesn't prevent races or reordering.

**5. Using `strtok`/`rand`/`localtime` from several threads**  
Hidden shared state: use the `_r` variants.

**6. Relaxed atomics for publication**  
Use release/acquire to publish data with a flag.

## 11. Best Practices

- Prefer designs with no shared mutable state (message passing, thread confinement).
- One lock per data structure; lock ordering documented.
- Keep critical sections tiny.
- Use `while` loops with condition variables.
- Run tests under ThreadSanitizer.
- Choose `seq_cst` unless you can justify weaker ordering.

## 12. Practice Exercises

### Beginner (5)

1. Run 4 threads that each add 1 to a counter 100000 times: show the lost updates, then fix with a mutex.
   *Hint: `counter++` not atomic.*
2. Replace the mutex counter with `atomic_fetch_add`.
   *Hint: `atomic_int`.*
3. Use `pthread_join` to collect the squares computed by 5 threads.
   *Hint: Return values via `void *`.*
4. Make a semaphore-limited printer that allows 2 jobs at once.
   *Hint: `sem_init(&s,0,2)`.*
5. Show `_Thread_local` with two threads.
   *Hint: Different values.*

### Intermediate (3)

6. Implement a thread-safe bounded queue and test with 3 producers and 3 consumers.
   *Hint: Mutex + 2 cond vars.*
7. Implement a barrier with a mutex and condition variable (and compare with `pthread_barrier_t`).
   *Hint: Count arrivals; generation counter.*
8. Run the readers-writers demo with a mutex instead of a rwlock and compare reader throughput.
   *Hint: `clock_gettime`.*

### Challenging (2)

9. Make dining philosophers deadlock on purpose, detect it with a watchdog thread, then fix it two different ways.
   *Hint: Everyone takes the left fork first.*
10. Implement a lock-free stack (Treiber stack) with CAS and explain the ABA problem.
   *Hint: `atomic_compare_exchange_weak` on the head.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Concurrency vs parallelism?
2. What is a critical section?
3. Why use `while` with `pthread_cond_wait`?
4. Mutex vs rwlock?
5. What is a data race?
6. How do you detect data races?
7. How to prevent dining-philosophers deadlock?
8. What makes a function thread-safe?
9. What are acquire and release?
10. Relaxed vs seq_cst?
11. CAS weak vs strong?
12. What is the ABA problem?

### Answers

1. Overlapping progress vs simultaneous execution.
2. Code accessing shared state that must be executed by one thread at a time.
3. Spurious wakeups; re-check the predicate.
4. Exclusive for all vs many readers or one writer.
5. Unsynchronized conflicting access to a non-atomic object: undefined behavior.
6. ThreadSanitizer or Helgrind.
7. Resource ordering, limit diners, or an arbitrator.
8. Correct behavior under concurrent calls: no unsynchronized shared state.
9. Release publishes earlier writes; acquire sees them after observing the released value.
10. Relaxed guarantees only atomicity; seq_cst gives a single total order.
11. Weak may fail spuriously (use in a loop) and can be faster.
12. A CAS succeeds although the value changed A->B->A, hiding intermediate changes.

## 14. Quick Revision

- Concurrency = structure, parallelism = simultaneity.
- Always `while (!pred) cond_wait`.
- Lock ordering prevents deadlock.
- Data races are undefined behavior: use mutex/atomics.
- Release/acquire publish data; relaxed is for counters.
- Run TSan.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [ThreadSanitizer documentation (Clang/LLVM)](https://clang.llvm.org/docs/ThreadSanitizer.html)
- [cppreference: C atomic operations](https://en.cppreference.com/w/c/atomic)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
