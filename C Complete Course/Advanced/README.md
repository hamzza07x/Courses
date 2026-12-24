# Advanced Level: Modules 21-30

> Language internals, algorithms, systems programming, concurrency, networking, tooling and security.

## 1. Introduction

The Advanced level turns you from someone who writes C into someone who can build and debug **systems**: you learn what the compiler and the standard really guarantee, implement industrial-strength data structures and algorithms, program the operating system (files, processes, threads, sockets), debug with professional tools, ship multi-file projects with real build systems and write code that resists attack. Estimated effort: 10-14 weeks at 8-10 hours per week. **Modules 24-27 and several projects use POSIX APIs: use Linux, macOS or WSL on Windows.** Everything else is portable C.

## 2. Modules 21-30 Overview

| # | Module | Main topics | Platform |
|---|---|---|---|
| 21 | [Advanced Pointers and Memory Concepts](Module%2021%20-%20Advanced%20Pointers%20and%20Memory%20Concepts/README.md) | Complex declarations, callbacks, `void*` generics, aliasing, alignment, memory layout, UB | Portable |
| 22 | [Advanced C Language Concepts](Module%2022%20-%20Advanced%20C%20Language%20Concepts/README.md) | Translation units, linkage, conversions, overflow, `_Generic`, variadics, atomics, `_Static_assert` | Portable |
| 23 | [Advanced Data Structures and Algorithms](Module%2023%20-%20Advanced%20Data%20Structures%20and%20Algorithms/README.md) | AVL, red-black, B-tree, trie, hashing, graph algorithms, sorting, DP, greedy, backtracking | Portable |
| 24 | [Advanced File and System Operations](Module%2024%20-%20Advanced%20File%20and%20System%20Operations/README.md) | POSIX file descriptors, `open/read/write/lseek`, `stat`, directories, `errno`, environment | POSIX (Linux/macOS/WSL) |
| 25 | [Operating System Concepts with C](Module%2025%20-%20Operating%20System%20Concepts%20with%20C/README.md) | `fork/exec/wait`, pipes, FIFOs, shared memory, signals, pthreads, mutexes, semaphores | POSIX (Linux/macOS/WSL) |
| 26 | [Multithreading and Concurrency](Module%2026%20-%20Multithreading%20and%20Concurrency/README.md) | Concurrency problems, rwlocks, condition variables, producer-consumer, memory ordering, atomics | POSIX (Linux/macOS/WSL) |
| 27 | [Networking with C](Module%2027%20-%20Networking%20with%20C/README.md) | Sockets, TCP/UDP, client-server, multi-client servers, error handling (loopback demos) | POSIX (Linux/macOS/WSL) |
| 28 | [Debugging, Testing and Optimization](Module%2028%20-%20Debugging%2C%20Testing%20and%20Optimization/README.md) | Warnings, GDB, assertions, unit tests, ASan/UBSan, Valgrind, profiling, optimization | Portable |
| 29 | [Build Systems and Professional Development](Module%2029%20-%20Build%20Systems%20and%20Professional%20Development/README.md) | Static/shared libraries, Make, CMake, toolchains, cross-compilation, Git, C89-C23 | Portable |
| 30 | [Secure C Programming](Module%2030%20-%20Secure%20C%20Programming/README.md) | Overflows, format strings, UAF, double free, validation, CERT C, CWE, hardening | Portable |

## 3. Systems Programming Summary

| Concept | Key calls | Remember |
|---|---|---|
| File descriptors | `open read write close lseek stat` | partial reads/writes, `EINTR`, check every return |
| Processes | `fork exec wait pipe dup2` | flush stdio before `fork`; reap children; close unused pipe ends |
| Signals | `sigaction kill sigprocmask` | handlers: async-signal-safe calls only, set a `volatile sig_atomic_t` flag |
| Memory mapping / IPC | `mmap shm_open mkfifo` | shared memory needs your own synchronization |
| Errors | `errno perror strerror` | read `errno` right after a failure |

## 4. Concurrency and Networking Overview

- **Threads:** `pthread_create/join`; protect shared data with a mutex or atomics; `while (!pred) cond_wait`; one global lock order; run tests under `-fsanitize=thread`.
- **Classic problems:** producer-consumer (mutex + 2 condition variables), readers-writers (rwlock), dining philosophers (lock ordering).
- **Memory model:** data races are undefined behavior; release/acquire publish data; `seq_cst` is the safe default.
- **Sockets:** server = `socket, bind, listen, accept`; client = `socket, connect`; `send/recv` may be partial; TCP is a byte stream (frame messages); UDP keeps datagram boundaries; multiplex with `poll`.
- **Always:** timeouts, size limits, validation of every byte from the network.

## 5. Advanced Algorithms Summary

| Problem | Algorithm | Time | Condition |
|---|---|---|---|
| Ordered map | AVL / red-black tree | O(log n) | balanced by rotations / colors |
| Disk-friendly index | B-tree | O(log n) | wide nodes, few I/Os |
| Prefix lookup | trie | O(key length) | memory heavy |
| Shortest path, one source | Dijkstra | O((V+E) log V) | no negative edges |
| Shortest path with negative edges | Bellman-Ford | O(VE) | detects negative cycles |
| All-pairs shortest path | Floyd-Warshall | O(V^3) | dense graphs |
| Minimum spanning tree | Kruskal / Prim | O(E log E) / O(E log V) | union-find / heap |
| Dependency order | topological sort (Kahn) | O(V+E) | DAG |
| Sorting | merge / quick / heap | O(n log n) | stable / fastest in practice / in place worst-case safe |
| Overlapping subproblems | dynamic programming | problem-specific | optimal substructure |
| Local choices are provably optimal | greedy | usually O(n log n) | needs a proof |
| Constraint search | backtracking | exponential worst case | prune early |

## 6. Debugging and Security Checklist

**Before you commit**

- [ ] Builds with `-std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion` and **zero warnings**
- [ ] Runs clean under `-fsanitize=address,undefined` with realistic input (and `-fsanitize=thread` for threaded code)
- [ ] Every `malloc`/`fopen`/`read`/`send`/`pthread_*` return value is checked
- [ ] Every buffer has a known size that is checked **before** copying; no `gets`, no unbounded `strcpy`/`sprintf`/`scanf("%s")`
- [ ] Arithmetic used for sizes/indexes is checked for overflow before use
- [ ] No `printf(user_input)`: format strings are constants
- [ ] Each allocation has one owner and one `free`; pointers are nulled after `free`
- [ ] Input from files/network/environment is validated with allow-lists
- [ ] Locks are always taken in the same order; no I/O under a lock
- [ ] Unit tests cover edge cases (0, 1, max, empty, NULL); a regression test exists for each fixed bug
- [ ] Release build uses `-O2 -D_FORTIFY_SOURCE=2 -fstack-protector-strong -fPIE -pie -Wl,-z,relro,-z,now`

## 7. Build Systems Reference

| Task | Command |
|---|---|
| Object file / link | `gcc -c a.c -o a.o` / `gcc a.o b.o -o app` |
| Static library | `ar rcs libx.a x.o` then `gcc main.c libx.a -o app` |
| Shared library | `gcc -fPIC -c x.c` and `gcc -shared -o libx.so x.o`; link `-L. -lx -Wl,-rpath,'$ORIGIN'` |
| Inspect | `nm`, `ldd`, `objdump -d`, `readelf -a`, `size`, `file` |
| Make | `target: deps` + TAB recipe; `$@ $< $^`; `.PHONY`; `make -j` |
| CMake | `cmake -S . -B build && cmake --build build` |
| Cross-compile | `aarch64-linux-gnu-gcc ...`, `--sysroot`, toolchain file, test with `qemu-user` |
| Git | `git switch -c topic`, `git add -p`, `git commit`, `git rebase -i`, `git bisect` |

## 8. Advanced Projects

| Project | What it practices | Platform |
|---|---|---|
| [Custom Memory Allocator](Projects/Custom%20Memory%20Allocator/README.md) | A teaching implementation of `malloc`/`calloc`/`realloc`/`free` on top of one fixed arena: first-fit search, block splitting, immediate coalescing of neighbors through boundary information, 16-byte alignment, misuse detection (double free, foreign pointers) and a heap consistency checker | Portable |
| [Mini Shell](Projects/Mini%20Shell/README.md) | A small Unix shell: it reads commands, runs them with `fork`/`execvp`, connects pipelines with `pipe`/`dup2`, supports redirections, background jobs, `cd`/`pwd`/`export`/`exit`, quoting, `$VAR` and `$?` | POSIX only |
| [Multithreaded File Search Utility](Projects/Multithreaded%20File%20Search%20Utility/README.md) | `grep -r` with threads: the main thread walks a directory tree and feeds file names to a pool of worker threads that search each file line by line | POSIX only |
| [TCP Chat Application](Projects/TCP%20Chat%20Application/README.md) | A multi-user chat room over TCP: one single-threaded server multiplexes all clients with `poll()`; the client multiplexes the keyboard and the socket with `poll()` too | POSIX only |
| [HTTP Server](Projects/HTTP%20Server/README.md) | A minimal HTTP/1.0 static-file server with security checks: it parses requests, maps URLs to files below a document root, sets `Content-Type`/`Content-Length`, supports GET and HEAD, and serves each connection in its own thread | POSIX only |
| [Custom Data Structure Library](Projects/Custom%20Data%20Structure%20Library/README.md) | `libds`: a reusable library with six containers: dynamic array (`Vec`), doubly linked list (`List`), string-keyed hash map (`Map`), binary heap (`Heap`), ring buffer (`Ring`) and string builder (`StrBuf`), plus a 8,700-check self-test | Portable |
| [Database Engine Fundamentals](Projects/Database%20Engine%20Fundamentals/README.md) | A persistent key-value store in the log-structured (*Bitcask*) design: every write appends a checksummed record to one file, an in-memory hash index points each key at its newest record, deletes append tombstones, compaction rewrites only live data, and opening the file recovers from a torn tail | Portable |
| [File Compression Utility](Projects/File%20Compression%20Utility/README.md) | A lossless compressor/decompressor using **canonical Huffman coding**: the compressor counts byte frequencies, builds an optimal prefix code with a min-heap, stores only the code lengths, and writes the encoded bit stream; the decompressor rebuilds the same code, decodes, and verifies a CRC-32 | Portable |
| [Operating System Components](Projects/Operating%20System%20Components/README.md) | User-space **simulations** of five classic kernel policies, each checked against the well-known textbook answers: CPU scheduling (FCFS, SJF, Round Robin), page replacement (FIFO, LRU, Optimal, Belady's anomaly), contiguous memory allocation (first/best/worst-fit), the Banker's deadlock-avoidance algorithm and disk-arm scheduling (FCFS, SSTF, SCAN, C-SCAN) | Portable |
| [Command-Line Text Editor](Projects/Command-Line%20Text%20Editor/README.md) | A small terminal text editor in the style of *kilo*: raw terminal mode, ANSI escape output, cursor movement, insertion/deletion, line splitting and joining, search, safe saving and an unsaved-changes guard | POSIX only |

Every project has a README with architecture, build instructions, a **real captured session**, validation notes and extension ideas. See each README for the platform. Projects marked "POSIX only" build on Linux, macOS and WSL.

## 9. Professional Development Roadmap

1. **Months 1-2: depth.** Read *Modern C* (free from its author) or *Effective C*; reimplement `strlen/qsort/printf` family; fuzz your own parsers.
2. **Months 2-4: systems.** Work through *The Linux Programming Interface* chapters on files, processes, signals, sockets; rebuild `ls`, `cat`, `grep`, a shell and a web server.
3. **Months 3-6: portfolio.** Publish 3-4 repositories with README, build files, tests, CI (GitHub Actions) and sanitizer runs: allocator, key-value store, mini shell, network service.
4. **Months 4-8: community.** Read the source of SQLite, Redis or the Linux kernel; fix a small bug or documentation issue in an open-source C project.
5. **Continuous:** keep a debugging journal, learn `perf`, `strace`, `gdb`, `valgrind`; follow CERT C and CWE; read the WG14 papers for C23.

See [What To Do Next](../What%20To%20Do%20Next/README.md) for the detailed 30/60/90-day plans.

## 10. Completion Checklist

- [ ] Module 21: Advanced Pointers and Memory Concepts (README read, program run, exercises done)
- [ ] Module 22: Advanced C Language Concepts (README read, program run, exercises done)
- [ ] Module 23: Advanced Data Structures and Algorithms (README read, program run, exercises done)
- [ ] Module 24: Advanced File and System Operations (README read, program run, exercises done)
- [ ] Module 25: Operating System Concepts with C (README read, program run, exercises done)
- [ ] Module 26: Multithreading and Concurrency (README read, program run, exercises done)
- [ ] Module 27: Networking with C (README read, program run, exercises done)
- [ ] Module 28: Debugging, Testing and Optimization (README read, program run, exercises done)
- [ ] Module 29: Build Systems and Professional Development (README read, program run, exercises done)
- [ ] Module 30: Secure C Programming (README read, program run, exercises done)
- [ ] All 10 advanced projects built, run and read (at least 5 extended by me)
- [ ] I can explain undefined, unspecified and implementation-defined behavior with examples
- [ ] I can write, compile and debug a multithreaded program with ThreadSanitizer
- [ ] I can build a static and a shared library and a Makefile from scratch
- [ ] I can find and fix a stack overflow, a use-after-free and an integer overflow with sanitizers

---

Back to the [course home](../README.md) | Previous: [Intermediate](../Intermediate/README.md) | Next: [What To Do Next](../What%20To%20Do%20Next/README.md)
