# What To Do Next

> You finished the course. This is a practical roadmap for turning that knowledge into skill, a portfolio and a career. Time estimates are guidelines: consistency beats intensity.

## 1. How to Revise C Effectively

- **Retrieve, do not re-read.** Close the README and rewrite the key program from memory (linked list, string functions, file copy). Compare, fix, repeat after 1 day, 1 week, 1 month (spaced repetition).
- **Type code, break code.** For every module, delete a line from a working program and predict the compiler/run-time result before running it.
- **Use the tools as teachers.** Compile with `-Wall -Wextra -Wpedantic` and read each warning; run under `-fsanitize=address,undefined`; step through with GDB. Explain what the tool is telling you.
- **Teach it.** Write a 1-page explanation of pointers, the stack vs heap, or undefined behavior for a classmate. If you cannot explain it simply, revisit it.
- **Keep an error log** (compiler message, cause, fix). After a month it is your personalized textbook.
- **Mock interviews:** answer the 'Interview Questions' of each module aloud in 90 seconds each.

## 2. How to Strengthen Problem-Solving Skills

1. **Read before you code.** Restate the problem, list inputs/outputs/constraints, work 2-3 examples by hand.
2. **Plan in comments:** write the algorithm as comments, then fill in code.
3. **Start with brute force,** then ask: what repeated work can be avoided? (hashing, sorting, two pointers, memoization).
4. **Test edge cases first:** empty input, one element, duplicates, maximum values, overflow, negative numbers.
5. **Time-box:** 20-30 minutes of honest struggle, then read a hint (not the solution), then solve again later without help.
6. **Review your solved problems** a week later: can you solve them cold?

## 3. Recommended DSA Practice Progression

| Phase | Weeks | Topics | Target (measurable) |
|---|---|---|---|
| 1 | 1-2 | arrays, strings, two pointers, prefix sums | 25 easy problems, each solved in <= 30 min |
| 2 | 3-4 | hash tables, stacks, queues, linked lists | 25 easy/medium; implement each structure from memory |
| 3 | 5-6 | recursion, backtracking, binary search, sorting | 20 medium; explain complexity of each answer |
| 4 | 7-8 | trees, heaps, tries, BST | 20 medium |
| 5 | 9-10 | graphs (BFS/DFS, Dijkstra, union-find, topological sort) | 15 medium |
| 6 | 11-12 | dynamic programming, greedy, bit tricks | 20 medium; 3 hard attempted |

Practice platforms (all free tiers): LeetCode (leetcode.com), Exercism's C track (exercism.org/tracks/c), HackerRank, Codeforces/AtCoder for contests. Solve everything **in C** at first: writing the data structure yourself is the point. Re-implement problems with ASan on.

## 4. How to Build Portfolio Projects

Quality beats quantity: 3-4 polished repositories outperform 15 abandoned ones.

**Each repository needs:** a README (what, why, build, usage, sample output, design notes, limitations), a `Makefile` or `CMakeLists.txt`, tests that run in CI (GitHub Actions: build with `-Wall -Wextra -Werror`, run tests, run ASan/UBSan), a license, and a `.gitignore`. Commit in small steps with clear messages.

**Suggested portfolio (pick from this course's projects and extend):**

1. **Key-value store with an index and a network protocol** (extend *Database Engine Fundamentals* with a TCP server).
2. **Mini shell with job control** (extend *Mini Shell*).
3. **HTTP server with epoll, keep-alive and a thread pool** (extend *HTTP Server*) plus a benchmark chart.
4. **A small interpreter** (tokenizer, parser, bytecode VM) in portable C.
5. **Compression tool** with LZ77 + Huffman (DEFLATE-like) compared to gzip.

Measurable goals: 60+ tests, zero sanitizer reports, a one-minute demo GIF in the README, documented design trade-offs.

## 5. How to Learn Linux System Programming

1. Be comfortable in a terminal: files, permissions, `grep`, `find`, `ps`, `top`, `strace`, `ltrace`, `lsof`, `man 2 open`.
2. Read **The Linux Programming Interface** (Michael Kerrisk) alongside the man pages at man7.org: do the exercises for files, processes, signals, pipes, sockets.
3. Re-implement core utilities: `cat`, `ls -l`, `cp -r`, `wc`, `grep`, `tail -f` (inotify), `ps` (parse `/proc`), `top`, `strace`-lite (`ptrace`).
4. Learn `epoll`, `eventfd`, `timerfd`, `signalfd`, `mmap`, `fcntl` locking, Unix domain sockets, `getrlimit`, namespaces and cgroups basics.
5. Milestones: a daemon that logs to syslog and handles SIGHUP reload; a process supervisor; a `ps`/`top` clone reading `/proc`.

## 6. How to Explore Operating Systems Development

- Read **Operating Systems: Three Easy Pieces** (free at ostep.org) and build its projects (xv6-based labs or the simulators).
- Study **xv6** (MIT teaching OS, RISC-V) and the MIT 6.S081 labs, available online.
- Use the **OSDev wiki** (wiki.osdev.org): set up a cross-compiler (`x86_64-elf-gcc` or `riscv64-unknown-elf-gcc`), boot a "hello world" kernel in **QEMU**, then add a GDT/IDT, timer interrupts, a physical memory allocator, paging and a round-robin scheduler. Reuse ideas from this course's *Operating System Components* and *Custom Memory Allocator* projects.
- Milestone sequence: bootable kernel prints text -> keyboard interrupt -> memory manager -> kernel threads -> system calls -> user-mode program.
- Freestanding C: no libc, `-ffreestanding -nostdlib`, you provide `memcpy`, `memset` and a `printf`.

## 7. How to Learn Networking and Backend Development Using C

1. Finish **Beej's Guide to Network Programming** (beej.us/guide/bgnet) and the TCP/IP basics in *TCP/IP Illustrated*.
2. Build, in order: echo server (poll), chat server, HTTP/1.1 server with keep-alive, a reverse proxy, a Redis-compatible subset (the RESP protocol is simple).
3. Learn `epoll`/`kqueue`, non-blocking I/O, timers, buffer management, backpressure, graceful shutdown and logging.
4. Add TLS with OpenSSL/mbedTLS, then measure with `wrk`/`ab` and profile with `perf`.
5. Study real code: Redis, nginx, memcached, SQLite, libuv. Reading a mature C codebase teaches more than another toy.
6. Milestone: 10,000 concurrent idle connections on one thread; p99 latency measured and reported.

## 8. How to Contribute to Open-Source C Projects

1. Pick a project you **use** and whose code you can read (curl, git, SQLite, Redis, htop, tmux, jq, nginx, Linux kernel docs/drivers, GNU coreutils).
2. Read `CONTRIBUTING`, the coding style and the issue labels (`good first issue`, `documentation`).
3. Build it from source, run its tests, then reproduce a bug locally under ASan/Valgrind.
4. Start tiny: typo fix, test, documentation, warning cleanup. Send a clear patch/pull request: one change, why it is needed, how you tested.
5. Respond to review politely and quickly. Milestone: first merged contribution within 90 days; five by month 12.

## 9. How to Read and Understand Existing C Codebases

1. Build it, run it, and use the feature you will study. Find the `main` function or entry point.
2. Skim the layout (`tree`, `cloc`); read the README, headers (`.h` = the API) and data structure definitions **before** functions.
3. Use tools: `ctags`/`cscope`/`clangd` for navigation, `grep -rn`, `git log -p -- file` for the history of a function, `gdb` breakpoints to watch real execution, `ltrace`/`strace` for behavior.
4. Draw the data structures and the call graph for one feature; write the summary in your own words.
5. Modify a small thing (log a value, add a flag) and see what breaks. Good first reads: `kilo` (text editor, ~1,000 lines), `sds`/`dict` from Redis, SQLite's tokenizer and B-tree, `cJSON`.

## 10. How to Prepare for Technical Interviews

- **Fundamentals to explain fluently:** pointers vs arrays, stack vs heap, `malloc/free`, undefined behavior, `const`/`volatile`/`static`/`extern`, struct padding, endianness, bit manipulation, `fork/exec`, threads vs processes, mutex vs semaphore, TCP vs UDP, virtual memory.
- **Coding:** implement `strlen/strcpy/memcpy/atoi/itoa`, reverse a linked list, detect a cycle, LRU cache, ring buffer, reader/writer with condition variables, binary search variants, merge sort, simple allocator, thread-safe queue.
- **Debugging questions:** be ready to find the bug in a short snippet (off-by-one, missing null terminator, use-after-free, integer promotion, race).
- **Process:** 8 weeks: 4 days/week of problems, 1 day of system-design/OS reading, 1 mock interview per week with a peer. Practice thinking aloud, stating assumptions and complexity.
- Use the 'Interview Questions' section in every module README as a question bank (120+ answered questions).

## 11. Recommended Advanced Books

| Book | Why |
|---|---|
| *The C Programming Language*, Kernighan and Ritchie (2nd ed.) | The classic, concise definition of C (C89) |
| *C Programming: A Modern Approach*, K. N. King | The best long-form C textbook |
| *Modern C*, Jens Gustedt | Current C (C17/C23) practices; free PDF from the author |
| *Effective C*, Robert C. Seacord | Modern safe C by the CERT author |
| *Expert C Programming: Deep C Secrets*, Peter van der Linden | Pointers, declarations, linking, folklore |
| *C Interfaces and Implementations*, David Hanson | Designing reusable C libraries |
| *21st Century C*, Ben Klemens | Tools and idioms around the language |
| *The Linux Programming Interface*, Michael Kerrisk | The Linux/POSIX system programming reference |
| *Advanced Programming in the UNIX Environment*, Stevens and Rago | The classic systems text |
| *Computer Systems: A Programmer's Perspective*, Bryant and O'Hallaron | How hardware, compilers, linking and memory fit together |
| *Operating Systems: Three Easy Pieces*, Arpaci-Dusseau | Free, excellent OS text |
| *Secure Coding in C and C++*, Robert C. Seacord | Vulnerability classes and fixes |
| *Hacker's Delight*, Henry S. Warren | Bit tricks and arithmetic algorithms |
| *Introduction to Algorithms* (CLRS) / *Algorithms*, Sedgewick and Wayne | Algorithms theory and practice |
| *The Art of Debugging with GDB, DDD, and Eclipse*, Matloff and Salzman | Debugging technique |

## 12. Recommended Websites and Documentation

- cppreference C reference: https://en.cppreference.com/w/c
- GCC manual: https://gcc.gnu.org/onlinedocs/
- Linux man pages: https://man7.org/linux/man-pages/
- POSIX specification: https://pubs.opengroup.org/onlinepubs/9699919799/
- SEI CERT C Coding Standard: https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard
- CWE catalog: https://cwe.mitre.org/
- ISO C working group (WG14): https://www.open-std.org/jtc1/sc22/wg14/
- GNU Make manual: https://www.gnu.org/software/make/manual/ and CMake docs: https://cmake.org/cmake/help/latest/
- Beej's Guide to Network Programming: https://beej.us/guide/bgnet/
- OSTEP (free OS book): https://ostep.org/ and the OSDev wiki: https://wiki.osdev.org/
- Compiler Explorer (see the assembly of your code): https://godbolt.org/
- Kilo text editor walkthrough: https://viewsourcecode.org/snaptoken/kilo/
- Pro Git: https://git-scm.com/book/en/v2

*These are long-standing, well-known sites; the build environment had no general internet access, so the links were not fetched during course creation. If one has moved, search for the title.*

## 13. Recommended YouTube Channels and Playlists

Links are intentionally **not** given: they could not be verified from the build environment, and a wrong link wastes your time. Search for these by name and judge quality by whether the instructor compiles and debugs code live:

- **CS50** (Harvard): lectures on C, memory, data structures; a good complement to Modules 01-14.
- **freeCodeCamp.org**: long-form full C programming courses.
- **Jacob Sorber**: short videos on C, threads, sockets and systems programming.
- **Computerphile**: how computers, compilers and operating systems work (concepts).
- **Low Level**: low-level programming, reverse engineering and security topics.
- **Neso Academy**: structured lectures on C, data structures and operating systems.
- **MIT OpenCourseWare** and **Stanford Online**: university-level systems/OS/algorithms playlists.
- Conference talks on C/C++ tooling, sanitizers and fuzzing (CppCon, LLVM Dev Meeting, FOSDEM) are worth searching once you read C comfortably.

## 14. A 30-Day Revision Roadmap

| Days | Focus | Daily work (about 1.5-2 h) | Measurable outcome |
|---|---|---|---|
| 1-3 | Modules 01-05 | re-type the 5 programs; 10 exercises | compile all with 0 warnings |
| 4-6 | Modules 06-08 | patterns, primes, GCD, recursion set | solve 15 control-flow/function problems |
| 7-9 | Modules 09-10 | arrays and strings: sort, search, string utilities | write `my_strlen/strcpy/strcmp/reverse` from memory |
| 10-12 | Modules 11-12 | pointers and function pointers | pass a self-made 20-question pointer quiz |
| 13-15 | Module 13 | dynamic memory, leaks, ASan | find 5 planted memory bugs |
| 16-17 | Modules 14-15 | structs, unions, enums | implement a tagged-union variant type |
| 18-19 | Modules 16-18 | storage classes, preprocessor, files | build a 3-file program + file-backed address book |
| 20-21 | Modules 19-20 | bits and data structures | implement stack, queue, list, BST, hash table |
| 22-23 | Modules 21-23 | advanced pointers, language rules, algorithms | explain strict aliasing; implement Dijkstra and merge sort |
| 24-25 | Modules 24-27 | POSIX, processes, threads, sockets | write a fork/pipe program and a threaded counter |
| 26-27 | Modules 28-30 | debugging, build systems, security | fix a buggy program using GDB and sanitizers |
| 28-29 | Mock interview | 2 timed sessions of 5 questions each | >= 80% answered without notes |
| 30 | Review | update your error log; plan days 31-90 | written 60-day project plan |

## 15. A 60-Day Practical Project Roadmap

| Days | Project | Deliverable and measurable goal |
|---|---|---|
| 31-36 | Extend **Custom Data Structure Library** | add iterators, a sorted map and benchmarks; 100+ tests, 0 sanitizer findings |
| 37-44 | Extend **Database Engine Fundamentals** | add `fsync`, a hint file and a TCP interface; survive a kill-9 test loop of 1,000 crashes |
| 45-51 | Extend **Mini Shell** | job control, globbing, history; pass a 50-case script test suite |
| 52-58 | New: **HTTP/1.1 server with epoll** | keep-alive and static files; 5,000 requests/second on a laptop (measure and report) |
| 59-60 | Write-up | README, design doc and a short blog post per project; CI badge green |

Use GitHub Actions from day 31: build with `-Werror`, run tests, run ASan/UBSan, run Valgrind on one job.

## 16. A 90-Day Professional Development Roadmap

| Days | Goal | Activities | Measurable outcome |
|---|---|---|---|
| 61-70 | Read real code | study `kilo`, Redis `dict`/`sds`, SQLite pager; write notes | 3 written code reviews of 300 lines each |
| 71-78 | Open source | build a project, reproduce a bug, fix a doc/test/warning | 1 pull request submitted |
| 79-85 | Specialize | choose one: systems/OS, networking/backend, embedded (STM32/AVR), security | a 2-week plan and a first working prototype |
| 86-90 | Career | update CV and GitHub profile (pin 3-4 repos), 5 mock interviews, apply to 10 roles or internships | 5 mock interviews done; 10 applications sent |

**After day 90:** keep a weekly rhythm: 1 reading session (book or source code), 1 project session, 1 practice session (problems or interviews). Re-evaluate every quarter.

---

Back to the [course home](../README.md) | Previous: [Advanced](../Advanced/README.md)
