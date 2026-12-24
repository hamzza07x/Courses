# Module 28: Debugging, Testing and Optimization

> **Level:** Advanced | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Writing code is the easy half. Professionals find bugs early (warnings, tests, static analysis), find the rest quickly (debugger, sanitizers, Valgrind) and prove performance claims by measuring. This module gives you that workflow. The folder contains `debugging_testing_and_optimization.c` (testing and optimization techniques) and `bugs_for_sanitizers.c` (intentional bugs to practice on).

## 2. Learning Objectives

By the end of this module you will be able to:

- Use GCC warning and debug flags effectively.
- Debug with GDB: breakpoints, watchpoints, stack traces, core dumps.
- Write assertions, unit tests and integration tests.
- Apply static and dynamic analysis: AddressSanitizer, UndefinedBehaviorSanitizer, Valgrind.
- Profile memory and CPU and apply optimization techniques safely.
- Write readable, defensive code.

## 3. Prerequisites

Modules 12-14 and 20-21 (pointers, memory, structures, undefined behavior).

## 4. Detailed Conceptual Explanation

### 4.1. Compiler warnings

The compiler is your cheapest reviewer. Use `-Wall -Wextra -Wpedantic`, add `-Wshadow -Wconversion -Wsign-conversion -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes -Wnull-dereference -Wdouble-promotion`, and `-Werror` in CI. Treat every warning as a bug until proven harmless; silence only with a fix or an explicit, commented suppression. GCC 10+ also offers `-fanalyzer` (static path analysis for double free, leaks, NULL derefs).

### 4.2. GCC compiler flags

`-std=c17` language standard; `-g` debug symbols (`-g3` includes macros); `-O0` (debugging), `-O1/-O2/-O3`, `-Os` (size), `-Og` (debug-friendly optimization); `-DNAME=val` define macros, `-DNDEBUG` disables `assert`; `-I`, `-L`, `-l` paths and libraries; `-c`, `-E`, `-S` stop after a stage; `-fsanitize=address,undefined`, `-fsanitize=thread`; `-fstack-protector-strong`, `-D_FORTIFY_SOURCE=2`; `-pg` (gprof); `-fno-omit-frame-pointer` (better profiles/traces); `-march=native` (machine-specific, not portable).

### 4.3. Debugging fundamentals

Method: **reproduce** the bug reliably, **minimize** the input, **form a hypothesis**, **test it** (print, assert or debugger), **fix the cause not the symptom**, **add a regression test**. Compile with `-g -O0` so variables and lines match the source. Read the first error/warning first. Printf debugging (to stderr, with file/line) is valid; a debugger lets you inspect without recompiling. Rubber-duck explain the code line by line.

### 4.4. GDB

The GNU debugger: `gdb ./prog` (or `gdb --args ./prog arg`), `run`, `next`/`step`/`finish`/`continue`, `print expr`, `display expr`, `info locals`, `info args`, `x/8xb &var` (examine memory), `list`, `layout src` (TUI), `up`/`down` (stack frames). Debug builds: `gcc -g -O0`. Visual front-ends: VS Code (C/C++ extension), CLion, `gdb -tui`. On macOS use LLDB (`lldb`) with similar commands.

### 4.5. Breakpoints

`break main`, `break file.c:42`, `break function if i == 100` (conditional), `tbreak` (temporary), `info breakpoints`, `delete N`. A breakpoint stops the program before the line executes, letting you inspect state.

### 4.6. Watchpoints

`watch var` (stop when the value **changes**), `rwatch` (read), `awatch` (read or write), also `watch *(int *)0x...`. Hardware watchpoints are fast and ideal for 'who corrupted this variable?'.

### 4.7. Stack traces

`bt` (backtrace) / `bt full` shows the chain of calls that led to the current point (and locals). It answers 'how did we get here?' for crashes (SIGSEGV) and assertion failures. Programs can print traces with `backtrace()` (glibc, `<execinfo.h>`) and sanitizers print them automatically.

### 4.8. Core dumps

A **core dump** is a snapshot of a crashed process's memory. Enable: `ulimit -c unlimited` (location/format governed by `/proc/sys/kernel/core_pattern`, `coredumpctl` on systemd). Analyze post-mortem: `gdb ./prog core` then `bt`. Always keep the exact binary built with `-g`. Core files can contain secrets: protect them.

### 4.9. Assertions

`assert(cond)` (`<assert.h>`) aborts with file, line and expression if `cond` is false; compiled out with `-DNDEBUG`. Use for **programmer errors** and invariants (impossible states), never for runtime errors (bad user input, failed `malloc`), and **never put side effects inside** (they disappear in release builds). `_Static_assert` checks at compile time.

### 4.10. Unit testing

Test one function in isolation with small, fast, deterministic tests that cover normal cases, boundaries (0, 1, max, empty, NULL) and failures. A framework can be as small as the demo's `EXPECT_EQ` macros or use Unity, Check, CMocka or Criterion. Structure: arrange, act, assert. Run tests on every build; add a test for every fixed bug.

### 4.11. Integration testing

Test several units together through their real interfaces (parser + evaluator, module + file, client + server on loopback). It finds interface mismatches that unit tests cannot. Keep them reliable: no dependence on external networks, time or random numbers unless controlled.

### 4.12. Static analysis

Examines code **without running it**: compiler warnings, `gcc -fanalyzer`, `clang --analyze` / `scan-build`, `cppcheck`, `clang-tidy`, Coverity, CodeQL. Finds likely NULL dereferences, leaks, uninitialized variables, buffer overruns and style problems; expect false positives and tune.

### 4.13. Dynamic analysis

Examines the program **while it runs**: sanitizers, Valgrind, fuzzers (libFuzzer, AFL++), profilers. Finds bugs that only occur on real execution paths; needs good tests or inputs to reach them.

### 4.14. AddressSanitizer

`-fsanitize=address -g` instruments memory accesses to detect heap/stack/global buffer overflows, use-after-free, use-after-return (option), double free and leaks (LeakSanitizer). About 2x slower and 2-3x memory. The report shows the access, the allocation and the free stack traces. Try `./bugs heap-overflow` from `bugs_for_sanitizers.c`. Tip: `export ASAN_OPTIONS=detect_leaks=1:abort_on_error=0`.

### 4.15. UndefinedBehaviorSanitizer

`-fsanitize=undefined` detects signed overflow, invalid shifts, misaligned/NULL pointer use, out-of-bounds array indexes with known bounds, bad enum/bool values, missing returns and more. Use `-fno-sanitize-recover=undefined` to stop at the first error. Combine with ASan: `-fsanitize=address,undefined`.

### 4.16. Valgrind

`valgrind --leak-check=full --track-origins=yes ./prog` runs the **unmodified binary** in an instrumented virtual CPU (20-50x slower): reports invalid reads/writes, uninitialized-value use (which ASan does not detect), double frees and leaks. Other tools: Massif (heap profile), Callgrind (call graph), Helgrind/DRD (thread races). Linux/macOS (limited on newer macOS); not installed in every environment.

### 4.17. Memory profiling

Measure who allocates what and when: count allocations (the demo's `counted_malloc/free` wrappers), `valgrind --tool=massif` + `ms_print`, `heaptrack`, `/proc/self/status` (VmRSS), `malloc_stats`, `LD_PRELOAD` allocators. Look for growth over time (leak), churn (many short allocations), peak usage and fragmentation.

### 4.18. Performance profiling

**Measure first.** Tools: `time`, `clock_gettime(CLOCK_MONOTONIC)` for micro-timing, `gprof` (compile with `-pg`), `perf record`/`perf report` (Linux sampling profiler), `valgrind --tool=callgrind` with KCachegrind, flame graphs. Profile an optimized build (`-O2 -g -fno-omit-frame-pointer`), with realistic data, repeat runs, and watch for noise.

### 4.19. Optimization techniques

Order of importance: **algorithm and data structure** (O(n^2) to O(n log n): the demo's `strcat` loop vs end-pointer append), avoid repeated work (hoist invariants, cache, memoize), **memory behavior** (contiguous arrays, row-major traversal, struct-of-arrays, fewer allocations), compiler help (`-O2`, `restrict`, `static inline`, `-flto`), and only then micro-tuning. Don't optimize without a measurement; don't sacrifice correctness; verify with tests; keep the clear version nearby.

### 4.20. Code readability

Readable code is debuggable code: meaningful names, small functions with one job, consistent style (`clang-format`), no magic numbers (named constants/`enum`), comments explain *why*, shallow nesting (early returns), const-correctness, limited scope, and tests that document behavior.

### 4.21. Defensive programming

Assume the caller, the user, the network and the OS will all do the wrong thing. Validate inputs at boundaries, check every return value, initialize everything, use `size_t`/bounds checks, return error codes or status enums, prefer failing fast with clear messages, assert invariants, limit mutability, release resources on every path (single cleanup label), and keep API contracts documented. Defensive does not mean hiding bugs: log or abort on 'impossible' states in debug builds.

## 5. Syntax and Rules

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -g -O0 prog.c -o prog
gcc -std=c17 -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined prog.c -o prog_asan
gdb ./prog          # break main | run | next | print x | bt | watch x | info locals
valgrind --leak-check=full --track-origins=yes ./prog
gcc -O2 -pg prog.c -o prog && ./prog && gprof prog gmon.out | head
ulimit -c unlimited && ./prog && gdb ./prog core
```

## 6. Practical Examples

```c
#define EXPECT_EQ(a, e) do { long long x_ = (a), y_ = (e); if (x_ != y_) printf("FAIL %s:%d %s=%lld expected %lld\n", __FILE__, __LINE__, #a, x_, y_); } while (0)
```

## 7. Source Code Explanation

The file [`debugging_testing_and_optimization.c`](debugging_testing_and_optimization.c) is the runnable companion to this README. Additional runnable programs in this folder: `bugs_for_sanitizers.c`.

**Main program:** lists useful GCC flags, shows `assert`, runs 21 unit and integration checks through a tiny macro framework (including edge cases: empty strings, NULL, overflow, `INT_MIN / -1`), demonstrates defensive APIs returning status enums, accounts for allocations with wrapper functions and compares an O(n^2) and an O(n) string builder with `clock()`. **`bugs_for_sanitizers.c`:** nine intentionally buggy cases (heap/stack overflow, use-after-free, double free, leak, signed overflow, NULL dereference, bad shift, uninitialized read). In the build environment each case up to `bad-shift` was run with `-fsanitize=address,undefined` and produced the report named in the table the program prints; `uninit-read` needs Valgrind or MemorySanitizer and was not run here.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic debugging_testing_and_optimization.c -o debugging_testing_and_optimization
./debugging_testing_and_optimization
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g debugging_testing_and_optimization.c -o debugging_testing_and_optimization
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined debugging_testing_and_optimization.c -o debugging_testing_and_optimization_san
./debugging_testing_and_optimization_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `debugging_testing_and_optimization.exe`; run it as `./debugging_testing_and_optimization.exe` (or `debugging_testing_and_optimization.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== compiler warnings and GCC flags ===
  -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wformat=2 -Wstrict-prototypes -Werror (CI)
  -g debug info | -O0 debug / -O2 release | -fsanitize=address,undefined | -fsanitize=thread | -fanalyzer (static analysis, GCC 10+) | -DNDEBUG disables assert

=== assertions ===
  assert passed. Use assert for impossible states, NOT for user input or recoverable errors; never put side effects inside assert().

=== unit and integration testing ===
  unit tests (one function at a time, including edge cases):
  integration tests (several units working together):
  21 checks run, 0 failed -> all passed

=== defensive programming ===
  safe_divide(10,0) rejected: yes; parse_int("abc") reported: invalid; NULL arguments handled without crashing
  principles: validate inputs at boundaries, check every return value, fail early with clear messages, initialize everything, minimize scope/mutability, assert invariants, no magic numbers.

=== memory profiling (allocation accounting) ===
  allocations=2 frees=1 bytes requested=2100 -> unfreed blocks=1 (a leak report: this program 'forgets' b on purpose, then frees it)
  real tools: valgrind --leak-check=full ./prog | valgrind --tool=massif (heap over time) | ASan/LeakSanitizer | heaptrack.

=== performance profiling and optimization ===
  same result length (40000 == 40000): yes; O(n) version faster than O(n^2) version: yes
  workflow: make it correct -> measure (gprof -pg, perf record/report, valgrind --tool=callgrind, clock_gettime) -> fix the hottest spot -> measure again.
  techniques: better algorithm/data structure, avoid repeated work, cache-friendly loops (row-major), fewer allocations, -O2/-O3, `restrict`, inline small hot functions.

=== debugging tools (not runnable inside this program) ===
  gdb ./dto: break main | run | next/step | print var | bt (stack trace) | watch var (watchpoint) | tbreak | info locals | finish
  core dumps: ulimit -c unlimited; run; gdb ./dto core (post-mortem backtrace). Sanitizers: see bugs_for_sanitizers.c.
  readability: small functions, meaningful names, consistent style (clang-format), comments for 'why', tests as documentation.


======== bugs_for_sanitizers.c (separate program: gcc ... bugs_for_sanitizers.c -o bugs_for_sanitizers) ========
Practice cases (run each with the sanitizer build and read the report):
  heap-overflow    expected tool report: ASan: heap-buffer-overflow
  stack-overflow   expected tool report: UBSan: index 4 out of bounds for type 'int [4]' (with -fsanitize=undefined; ASan reports stack-buffer-overflow if the bounds check is off)
  use-after-free   expected tool report: ASan: heap-use-after-free
  double-free      expected tool report: ASan: attempting double-free
  leak             expected tool report: LeakSanitizer: detected memory leaks
  signed-overflow  expected tool report: UBSan: signed integer overflow
  null-deref       expected tool report: UBSan/ASan: null pointer / SEGV
  bad-shift        expected tool report: UBSan: shift exponent 40 is too large
  uninit-read      expected tool report: valgrind: conditional jump depends on uninitialized value
```

## 10. Common Mistakes

**1. Debugging an optimized binary**  
Variables are optimized away: use `-O0 -g` (or `-Og`).

**2. Ignoring warnings**  
Most warnings point at real bugs.

**3. `assert` with side effects**  
`assert(i++ < n)` disappears under `NDEBUG`.

**4. Optimizing without measuring**  
You usually optimize the wrong thing.

**5. Testing only the happy path**  
Add boundaries, NULL, empty and failure cases.

**6. Fixing the symptom**  
Find the root cause; add a regression test.

## 11. Best Practices

- CI: build with `-Wall -Wextra -Werror` and run tests under ASan/UBSan.
- Keep a fast unit-test suite run on every change.
- Use `-g` always; strip only release binaries.
- Prefer assertions for invariants and error codes for runtime failures.
- Profile with realistic data before optimizing.
- Write the regression test before fixing the bug.

## 12. Practice Exercises

### Beginner (5)

1. Compile a program with and without `-Wall -Wextra` and compare warnings.
   *Hint: Use uninitialized variable.*
2. Set a breakpoint in GDB, step through a loop and print a variable.
   *Hint: `break`, `next`, `print`.*
3. Add an `assert` for a function precondition and trigger it.
   *Hint: Pass NULL.*
4. Write three tests for `max(a,b)` including equal values.
   *Hint: Boundaries.*
5. Run the `heap-overflow` case with ASan and read the report.
   *Hint: Find the line number in the trace.*

### Intermediate (3)

6. Use a watchpoint to find where a global is corrupted.
   *Hint: `watch global`.*
7. Enable core dumps, crash a program and get a backtrace from the core file.
   *Hint: `ulimit -c unlimited`.*
8. Write a unit-test suite for your string-reverse and parse functions with 15+ cases.
   *Hint: Edge cases.*

### Challenging (2)

9. Write a leak checker that wraps malloc/free (with file/line macros) and prints unfreed blocks at exit.
   *Hint: Linked list of records, `atexit`.*
10. Fuzz your `parse_int` with random strings for 1 million iterations under ASan/UBSan and report any crash.
   *Hint: `rand()` or libFuzzer.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does `-g` do?
2. `break` vs `watch`?
3. What is a core dump?
4. assert vs error handling?
5. What does ASan detect?
6. What does UBSan detect?
7. Valgrind vs ASan?
8. Static vs dynamic analysis?
9. Unit vs integration test?
10. How to profile?
11. Why compile with `-O0 -g` to debug?
12. Name three optimization techniques.

### Answers

1. Adds debug information for debuggers.
2. Breakpoint stops at a location; watchpoint stops when a value changes.
3. A snapshot of a crashed process's memory for post-mortem debugging.
4. assert checks programmer errors/invariants; errors from users/OS need handling.
5. Buffer overflows, use-after-free, double free, leaks.
6. Signed overflow, invalid shifts, null/misaligned use and other undefined behavior.
7. Valgrind runs the unmodified binary (slower, finds uninitialized reads); ASan is compile-time instrumentation (faster).
8. Without running vs while running.
9. One unit in isolation vs several units together.
10. Measure with perf/gprof/callgrind on realistic data, fix the hot spot, measure again.
11. Optimization reorders and removes code and variables.
12. Better algorithm, avoid repeated work, cache-friendly access.

## 14. Quick Revision

- Warnings + sanitizers + tests catch most bugs.
- GDB: break, watch, bt, print.
- assert = invariants; errors = status codes.
- ASan/UBSan in development, Valgrind when needed.
- Profile, then optimize algorithm first.
- Readable, defensive code is easier to debug.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [GDB documentation](https://sourceware.org/gdb/documentation/)
- [AddressSanitizer (Clang docs)](https://clang.llvm.org/docs/AddressSanitizer.html)
- [Valgrind user manual](https://valgrind.org/docs/manual/manual.html)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
