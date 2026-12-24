# Module 25: Operating System Concepts with C

> **Level:** Advanced | **C standard used:** C17 + POSIX.1-2008 | **Platform:** **Linux / POSIX only.** On Windows use WSL (Windows Subsystem for Linux) or a Linux VM; plain MinGW GCC does not provide this POSIX API.

## 1. Introduction

Operating systems run programs as **processes**, let them talk with **inter-process communication** (IPC), notify them with **signals** and let one process do several things at once with **threads**. This module is a guided tour of each mechanism with working code; Module 26 goes deeper into concurrency.

## 2. Learning Objectives

By the end of this module you will be able to:

- Create, replace and wait for processes with `fork`, `exec` and `waitpid`, and interpret exit codes.
- Use pipes, named pipes (FIFOs), shared memory and understand message queues.
- Install signal handlers safely with `sigaction`.
- Create and join POSIX threads and protect shared data with mutexes, semaphores and condition variables.
- Recognize race conditions and deadlocks and apply atomic operations.

## 3. Prerequisites

Modules 12-13, 18, 24 (pointers, memory, files, system calls). Linux, macOS or WSL.

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to system programming

System programming means writing software that uses OS services directly: processes, files, memory mapping, signals, threads, sockets. It requires care with resources (leaks across `fork`, descriptors), error codes and concurrency. This code runs on POSIX systems; on plain Windows use WSL or the Win32 API (`CreateProcess`, `CreateThread`, named pipes).

### 4.2. Processes

A **process** is a running program with its own address space, file descriptor table, environment and process ID (PID). The kernel schedules processes; each has a parent (`getppid`). Processes are isolated: a crash in one does not corrupt another's memory.

### 4.3. Process creation and fork()

`pid_t fork(void)` duplicates the calling process. It returns **twice**: 0 in the child, the child's PID in the parent, -1 on failure. The child gets a copy of the memory (copy-on-write) and inherited descriptors. **Flush stdio buffers before `fork`** or the buffered text is printed twice. Children should leave via `_exit` (not `exit`) when they must not run the parent's atexit handlers or flush its buffers.

### 4.4. exec() family

`execl`, `execlp`, `execv`, `execvp`, `execve` **replace** the current program image with a new one; the PID stays. They return only on error (then usually `_exit(127)`). The classic shell pattern is `fork()` then `exec()` in the child and `wait()` in the parent. Descriptors without `FD_CLOEXEC` stay open across `exec`.

### 4.5. wait() and waitpid()

`wait(&status)` blocks until any child terminates; `waitpid(pid, &status, options)` waits for a specific child (`WNOHANG` polls). Decode `status` with `WIFEXITED/WEXITSTATUS`, `WIFSIGNALED/WTERMSIG`. A terminated child not yet waited for is a **zombie** (it holds a process-table slot); a child whose parent died is an **orphan** adopted by init/systemd.

### 4.6. Process termination and Exit codes

A process ends via `return` from `main`, `exit(code)` (runs atexit handlers, flushes stdio), `_exit(code)` (immediate), `abort()` (SIGABRT) or a fatal signal. The low 8 bits of the code reach the parent: 0 = success, non-zero = failure by convention (`EXIT_SUCCESS`/`EXIT_FAILURE`; shells use 126/127 for exec problems and 128+N for 'killed by signal N').

### 4.7. Inter-process communication

Because processes have separate memory, they exchange data through the kernel: **pipes**, **FIFOs**, **shared memory**, **message queues**, **signals** (tiny notifications), **sockets** (also across machines, Module 27) and files. Choose by direction, relation of the processes, data size and synchronization needs.

### 4.8. Pipes

`pipe(int fd[2])` creates a unidirectional byte channel: write end `fd[1]`, read end `fd[0]`. After `fork`, each side closes the end it does not use; when all write ends are closed, `read` returns 0 (EOF). Writes up to `PIPE_BUF` (at least 512 bytes) are atomic. A write to a pipe with no readers raises `SIGPIPE`. Shell `a | b` is built from pipes.

### 4.9. Named pipes (FIFOs)

`mkfifo(path, mode)` creates a pipe with a name in the file system, so unrelated processes can use it with `open`. `open` blocks until both ends are opened (unless `O_NONBLOCK`). Remove with `unlink`.

### 4.10. Shared memory

The fastest IPC: processes map the same physical memory. `mmap(MAP_SHARED | MAP_ANONYMOUS)` before `fork` shares memory with children; `shm_open(name, ...)` + `ftruncate` + `mmap` shares **named** memory between unrelated processes (remove with `shm_unlink`; link with `-lrt` on old glibc). There is **no automatic synchronization**: use process-shared mutexes/semaphores or atomics.

### 4.11. Message queues

Kernel-managed queues of discrete messages: POSIX (`mq_open`, `mq_send`, `mq_receive`, `mq_close`, `mq_unlink`; `-lrt` on older glibc) and System V (`msgget`, `msgsnd`, `msgrcv`). They preserve message boundaries and support priorities/types. On Linux the POSIX queues may be disabled in containers; many designs prefer sockets or pipes today. The program describes them rather than depending on them so it runs everywhere.

### 4.12. Signals and Signal handling

A **signal** is an asynchronous notification: `SIGINT` (Ctrl+C), `SIGTERM`, `SIGKILL` (cannot be caught), `SIGSEGV`, `SIGCHLD`, `SIGUSR1/2`, `SIGPIPE`, `SIGALRM`. Send with `kill(pid, sig)` / `raise`. Install a **handler** with `sigaction` (not the legacy `signal`); in a handler call only **async-signal-safe** functions (`write`, `_exit`, ...), never `printf`/`malloc`, and communicate through `volatile sig_atomic_t` flags. `sigprocmask` blocks signals (they stay *pending*); `sigwait`/`signalfd` allow synchronous handling.

### 4.13. Threads and POSIX threads

A **thread** is an independent flow of execution inside a process, sharing its address space and descriptors but with its own stack and registers. Threads are cheaper than processes to create and communicate through shared memory, but a bug in one can corrupt all. **POSIX threads (pthreads)**: `#include <pthread.h>`, compile and link with `-pthread`.

### 4.14. Thread creation

`pthread_create(&tid, attr, start_routine, arg)` starts a thread running `void *start_routine(void *)`; `pthread_join(tid, &retval)` waits and collects the result; `pthread_detach` releases resources automatically; `pthread_exit(ptr)` ends the calling thread. Pass heap/global data, never the address of a local that may die before the thread reads it.

### 4.15. Race conditions

A **race condition** occurs when the result depends on the timing of unsynchronized accesses. A **data race** (two threads access one object, one writes, no synchronization) is **undefined behavior** in C11. `counter++` is read-modify-write, not atomic, so concurrent increments lose updates (the demo's racy counter is below the expected total).

### 4.16. Thread synchronization, Mutexes, Semaphores and Condition variables

**Mutex** (`pthread_mutex_t`): mutual exclusion around a critical section: `lock`, access, `unlock` (initialize statically with `PTHREAD_MUTEX_INITIALIZER`). **Semaphore** (`sem_t`, `<semaphore.h>`): counter with `sem_wait` (decrement/block) and `sem_post` (increment/wake): limits concurrent users of a resource or signals events. **Condition variable** (`pthread_cond_t`): wait until a predicate becomes true: `pthread_cond_wait(&cv, &mutex)` atomically unlocks and sleeps; **always re-check the predicate in a `while` loop** (spurious wakeups); `signal` wakes one, `broadcast` wakes all.

### 4.17. Deadlocks

Threads wait for each other forever. Four conditions: mutual exclusion, hold-and-wait, no preemption, **circular wait**. Prevent by acquiring multiple locks in one global order, holding few locks briefly, using `pthread_mutex_trylock` with back-off, and never calling unknown code while locked.

### 4.18. Atomic operations

`<stdatomic.h>` (C11) provides lock-free-capable read-modify-write operations: `atomic_fetch_add`, `atomic_compare_exchange_strong`, `atomic_load/store`. They make counters and flags race-free without a mutex and take optional memory orders (Module 26). The demo's atomic counter reaches the exact total.

## 5. Syntax and Rules

```c
pid_t p = fork();  if (p == 0) { execlp("ls", "ls", "-l", (char *)NULL); _exit(127); }
int st; waitpid(p, &st, 0);  WIFEXITED(st) ? WEXITSTATUS(st) : -1;
int fd[2]; pipe(fd);   mkfifo("/tmp/f", 0600);
struct sigaction sa = {0}; sa.sa_handler = h; sigaction(SIGUSR1, &sa, NULL);
pthread_create(&t, NULL, fn, arg);  pthread_join(t, &ret);
pthread_mutex_lock(&m); ... pthread_mutex_unlock(&m);
while (!ready) pthread_cond_wait(&cv, &m);
```
Build: `gcc -std=c17 -D_POSIX_C_SOURCE=200809L ... -pthread`.

## 6. Practical Examples

```c
pid_t pid = fork();
if (pid < 0) { perror("fork"); exit(1); }
if (pid == 0) { /* child */ _exit(7); }
int status; waitpid(pid, &status, 0);
printf("child exit code %d\n", WEXITSTATUS(status));
```

## 7. Source Code Explanation

The file [`operating_system_concepts_with_c.c`](operating_system_concepts_with_c.c) is the runnable companion to this README.

The program prints deterministic output by waiting for children and joining threads. `demo_processes` forks a child with exit code 42, `exec`s `echo`, and shows a signal-terminated child. `demo_pipe_fifo_shm` sends a message through an anonymous pipe, a FIFO, anonymous shared memory (child modifies, parent reads) and named POSIX shared memory. `demo_signals` installs a `sigaction` handler, shows blocking/pending signals. `demo_threads` runs four threads incrementing a racy, mutex-protected and atomic counter, then shows a semaphore, a condition variable and a `trylock` deadlock illustration.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic operating_system_concepts_with_c.c -o operating_system_concepts_with_c -pthread
./operating_system_concepts_with_c
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g operating_system_concepts_with_c.c -o operating_system_concepts_with_c -pthread
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined operating_system_concepts_with_c.c -o operating_system_concepts_with_c_san -pthread
./operating_system_concepts_with_c_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `operating_system_concepts_with_c.exe`; run it as `./operating_system_concepts_with_c.exe` (or `operating_system_concepts_with_c.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
Introduction: system programming means using OS services directly (processes, files, signals, threads) instead of only the C library.

=== processes: fork, exec, wait, waitpid, exit codes ===
child exited normally=1 with code 42
hello from exec()
exec'ed echo finished with code 0 (127 would mean exec failed)
signal-terminated child: WIFSIGNALED=1 signal=15 (SIGTERM=15)
zombie = terminated child not yet wait()ed; orphan = child whose parent died (adopted by init). Always wait for children.

=== IPC: pipe, named pipe (FIFO), shared memory ===
parent read from pipe: "message through an anonymous pipe"
named pipe (a file system entry usable by unrelated processes): "hello over a FIFO"
shared memory: child wrote 4242, parent sees 4242 (no copying, but YOU must synchronize access)
shm_open + mmap: "named POSIX shared memory" (other processes can shm_open the same name)
message queues: POSIX mq_open/mq_send/mq_receive (link with -lrt on older glibc) and System V msgget exist for typed, buffered messages; pipes/sockets are more common today.

=== signals and signal handling ===
handler ran for signal 10 (SIGUSR1=10); flag is volatile sig_atomic_t
while blocked the signal is pending: 1, handler not run yet: 1
after unblocking, handler ran: 1. SIGKILL and SIGSTOP can't be caught.

=== threads, race conditions, mutexes, semaphores, condition variables ===
expected 400000 | mutex-protected 400000 | atomic 400000 | racy <= expected: yes (racy value varies per run: lost updates)
semaphore: waiter was released by sem_post and returned 1
condition variable: waiter woke after the flag was set and returned 2
deadlock illustration: holding A then trylock(B) = 0 (acquired); if another thread held B and wanted A, both would wait forever.
prevent deadlock: acquire locks in one global order, hold few locks, use timeouts/trylock, avoid calling unknown code under a lock.
```

## 10. Common Mistakes

**1. Not flushing stdio before `fork`**  
Buffered output appears twice.

**2. Using `printf` in a signal handler**  
Not async-signal-safe. Set a flag, handle it in the main loop.

**3. Forgetting to `wait`**  
Zombie processes accumulate.

**4. `cond_wait` without a loop**  
Spurious wakeups and missed conditions.

**5. Passing the address of a loop variable to `pthread_create`**  
The variable changes (or dies) before the thread reads it.

**6. Locking in inconsistent order**  
Deadlock.

## 11. Best Practices

- Check `fork`, `exec`, `pipe`, `pthread_*` return values.
- Close unused pipe ends in each process.
- Use `sigaction`, keep handlers tiny.
- Protect shared data with one clear lock or atomics.
- Join (or detach) every thread.
- Define and document a global lock order.

## 12. Practice Exercises

### Beginner (5)

1. Fork a child that prints its PID and the parent's PID.
   *Hint: `getpid`, `getppid`.*
2. Run `ls -l` from your program with `fork` + `exec`.
   *Hint: `execlp`.*
3. Send a string from child to parent through a pipe.
   *Hint: Close unused ends.*
4. Start 3 threads that each print their number and join them.
   *Hint: Pass `(void*)(size_t)i`.*
5. Catch `SIGINT` and print a message once.
   *Hint: `volatile sig_atomic_t`.*

### Intermediate (3)

6. Implement `a | b` for two commands using `fork`, `pipe`, `dup2`, `exec`.
   *Hint: dup2 onto 0/1.*
7. Make two threads increment a shared counter 1,000,000 times each: measure lost updates, then fix with a mutex and with an atomic; compare run time.
   *Hint: `time`.*
8. Use a semaphore to run at most 3 of 10 threads at once.
   *Hint: `sem_init(&s, 0, 3)`.*

### Challenging (2)

9. Write a tiny shell: read a line, fork/exec, wait, support `exit`, `cd` and one pipe.
   *Hint: Mini shell project.*
10. Implement a thread-safe bounded queue (mutex + 2 condition variables) and test it with 4 producers and 4 consumers under ThreadSanitizer.
   *Hint: `-fsanitize=thread`.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does `fork` return?
2. What does `exec` do?
3. What is a zombie process?
4. exit vs _exit?
5. How do you read a child's exit code?
6. Pipe vs FIFO?
7. Why is shared memory fast but dangerous?
8. What may a signal handler safely do?
9. Race condition vs data race?
10. Why loop around `pthread_cond_wait`?
11. Four conditions for deadlock?
12. Mutex vs semaphore?

### Answers

1. 0 in the child, the child's PID in the parent, -1 on error.
2. Replaces the current program image; the PID stays.
3. A terminated child whose exit status has not been collected by `wait`.
4. `exit` runs atexit handlers and flushes stdio; `_exit` terminates immediately.
5. `waitpid` then `WEXITSTATUS` if `WIFEXITED`.
6. Pipe is anonymous (related processes); FIFO has a file-system name.
7. No copying, but no built-in synchronization.
8. Only async-signal-safe calls and set `volatile sig_atomic_t` flags.
9. Timing-dependent behavior vs unsynchronized conflicting access (undefined behavior).
10. Spurious wakeups and the predicate may change.
11. Mutual exclusion, hold-and-wait, no preemption, circular wait.
12. Mutex = one owner; semaphore = counter for N resources or signaling.

## 14. Quick Revision

- `fork` returns twice; `exec` replaces; `waitpid` collects.
- Flush before fork; `_exit` in children.
- Pipe = related processes, FIFO = named, shm = fastest, signals = notifications.
- Handlers: tiny and async-signal-safe.
- Threads share memory: lock or use atomics.
- Deadlock cure: global lock order.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [pthreads manual pages](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [signal-safety(7)](https://man7.org/linux/man-pages/man7/signal-safety.7.html)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
