# C Complete Course

**Author:** Muhammad Hamza

> A complete, hands-on journey from "what is a program?" to systems programming, concurrency, networking and secure C. 30 modules, 25 projects, 60 runnable programs, 300 exercises and 318 answered interview questions.

## Table of Contents

1. [Course introduction](#1-course-introduction)
2. [Course purpose](#2-course-purpose)
3. [Who should take this course?](#3-who-should-take-this-course)
4. [What you will learn](#4-what-you-will-learn)
5. [Prerequisites](#5-course-prerequisites)
6. [Software requirements](#6-software-requirements)
7. [GCC and VS Code setup](#7-gcc-and-vs-code-setup)
8. [Course roadmap](#8-complete-course-roadmap)
9. [Level descriptions](#9-beginner-intermediate-and-advanced-levels)
10. [All 30 modules](#10-all-30-modules)
11. [Practical projects](#11-practical-project-overview)
12. [How to navigate](#12-how-to-navigate-the-course)
13. [How to compile and run](#13-how-to-compile-and-execute-examples)
14. [Learning methodology](#14-recommended-learning-methodology)
15. [Assessment](#15-assessment-and-self-evaluation-strategy)
16. [References](#16-important-c-programming-references)
17. [Completion criteria](#17-course-completion-criteria)
18. [After the course](#18-what-to-do-after-completing-the-course)
19. [Verification status and known limitations](#19-verification-status-and-known-limitations)

## 1. Course Introduction

C is the language of operating systems, embedded devices, databases, compilers and high-performance software. This course teaches it **from zero**, explaining *why* things work and not only *how* to type them. Every one of the 30 modules has a detailed README (15 sections: objectives, theory, syntax, annotated code, real captured output, common mistakes, best practices, 10 exercises with hints, 10+ interview questions with answers, quick revision, further reading) and a runnable program of 60-300 lines that demonstrates each topic. The three levels end with practical projects, including a mini shell, an HTTP server, a key-value database engine and a Huffman compressor.

## 2. Course Purpose

- Give you a **correct** mental model of C: types, memory, pointers, the compilation model, and what is undefined or implementation-defined.
- Teach **modern, portable C (C17)** with strict warnings, sanitizers and tests from day one.
- Build the skills behind real software: data structures and algorithms, files, processes, threads, sockets, debugging, build systems and security.
- Produce a **portfolio** of working, documented programs.

## 3. Who Should Take This Course?

- Complete beginners who want a rigorous first language (some prior programming makes it faster, none is required).
- Computer-science students (data structures, operating systems, computer architecture, systems security courses).
- Self-taught developers from Python/Java/JavaScript who want to understand memory and the machine.
- Embedded, systems and security aspirants who need solid C before microcontrollers, kernels or exploit/defense work.

## 4. What You Will Learn

- **Beginner (01-10):** toolchain, syntax, data types, I/O, operators, decisions, loops, functions, arrays, strings.
- **Intermediate (11-20):** advanced functions, **pointers**, **dynamic memory**, structures, unions/enums, storage classes, preprocessor, file handling, bitwise programming, **data structures** (lists, stacks, queues, trees, heaps, hash tables, graphs).
- **Advanced (21-30):** advanced pointers and memory model, language rules (linkage, conversions, atomics), advanced data structures and algorithms (AVL, red-black, B-tree, trie, Dijkstra, DP...), POSIX files and system calls, processes/IPC/signals/threads, concurrency, sockets, debugging/testing/optimization, build systems and standards (C89-C23), secure C.

## 5. Course Prerequisites

- A computer and the ability to install software and use a text editor.
- Basic comfort with files, folders and a command line (Module 01 reviews what you need).
- High-school algebra. **No programming knowledge is assumed.**
- Advanced level: a Linux/macOS machine, a virtual machine, or Windows with WSL for the POSIX modules (24-27) and some projects.

## 6. Software Requirements

| Software | Purpose | Required? |
|---|---|---|
| **GCC** (a recent version; the course was tested only with GCC 13.3) or Clang | compiler (`-std=c17`) | yes |
| **GNU Make** | Module 29 and some projects | yes (from Module 29) |
| A code editor: **VS Code** (+ C/C++ extension) | editing and debugging | recommended |
| **Git** | version control | recommended |
| **GDB** | debugging (Module 28) | recommended |
| **Valgrind** | memory debugging (Linux) | optional |
| **CMake 3.16+** | Module 29 example | optional |
| **Python 3** | automated tests of the chat/HTTP projects | optional |
| **WSL 2** (Windows) | POSIX modules and projects | required on Windows for Modules 24-27 |

## 7. GCC and VS Code Setup

**Linux (Debian/Ubuntu/WSL):** `sudo apt update && sudo apt install build-essential gdb valgrind git cmake`

**macOS:** `xcode-select --install` (Clang, `gcc` is an alias) or `brew install gcc make cmake`.

**Windows (native):** install MSYS2 (https://www.msys2.org), open the *UCRT64* shell and run `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb make`, then add `C:\msys64\ucrt64\bin` to your PATH. For Modules 24-27 and POSIX projects install **WSL** (`wsl --install`) and use the Linux commands.

**Check:** `gcc --version` and `make --version`.

**VS Code:** install VS Code, add the *C/C++* extension, open the course folder, create a terminal (Ctrl+`), and compile with the commands below. To debug: compile with `-g`, press F5 and choose "C++ (GDB/LLDB)". Module 01 explains every step in detail.

## 8. Complete Course Roadmap

```mermaid
flowchart LR
    A["Beginner<br/>Modules 01-10<br/>syntax, control flow,<br/>functions, arrays, strings"] --> B["Beginner projects (7)"]
    B --> C["Intermediate<br/>Modules 11-20<br/>pointers, memory, structs,<br/>files, bits, data structures"]
    C --> D["Intermediate projects (8)"]
    D --> E["Advanced<br/>Modules 21-30<br/>internals, algorithms, POSIX,<br/>concurrency, networking,<br/>tooling, security"]
    E --> F["Advanced projects (10)"]
    F --> G["What To Do Next<br/>30/60/90-day plans"]
```

Suggested pace (estimates): Beginner 6-8 weeks, Intermediate 8-10 weeks, Advanced 10-14 weeks at 8-10 hours per week: about 6-8 months in total. Faster with experience; slower is fine.

## 9. Beginner, Intermediate and Advanced Levels

- **[Beginner](Beginner/README.md)** (Modules 01-10): fundamentals and first complete programs. Outcome: you can write and debug a 200-line console program with validated input.
- **[Intermediate](Intermediate/README.md)** (Modules 11-20): the heart of C: pointers, heap memory, structures, files, bits and data structures. Outcome: you can implement the standard data structures and persist data safely.
- **[Advanced](Advanced/README.md)** (Modules 21-30): internals, algorithms, systems programming and security. Outcome: you can design, build, debug and harden multi-file systems software.

## 10. All 30 Modules

| # | Level | Module | Topics | Source file | Platform |
|---|---|---|---|---|---|
| 01 | Beginner | [Introduction to C Programming](Beginner/Module%2001%20-%20Introduction%20to%20C%20Programming/README.md) | What programming and C are, history, GCC/MinGW/VS Code setup, first program, compilation pipeline | `introduction_to_c_programming.c` | Portable |
| 02 | Beginner | [Basic Syntax and Fundamentals](Beginner/Module%2002%20-%20Basic%20Syntax%20and%20Fundamentals/README.md) | Keywords, identifiers, variables, constants, comments, expressions, escape sequences, tokens | `basic_syntax_and_fundamentals.c` | Portable |
| 03 | Beginner | [Data Types](Beginner/Module%2003%20-%20Data%20Types/README.md) | int/float/double/char/void, modifiers, `sizeof`, limits, conversions and casts, float representation | `data_types.c` | Portable |
| 04 | Beginner | [Input and Output](Beginner/Module%2004%20-%20Input%20and%20Output/README.md) | `printf`/`scanf`, format specifiers, `getchar`/`putchar`, `fgets`/`puts`, safe input validation | `input_and_output.c` | Portable |
| 05 | Beginner | [Operators](Beginner/Module%2005%20-%20Operators/README.md) | Arithmetic, relational, logical, assignment, bitwise intro, `?:`, precedence and associativity | `operators.c` | Portable |
| 06 | Beginner | [Conditional Statements](Beginner/Module%2006%20-%20Conditional%20Statements/README.md) | `if`/`else`, ladders, `switch`, fall-through, conditional expressions | `conditional_statements.c` | Portable |
| 07 | Beginner | [Loops and Iteration](Beginner/Module%2007%20-%20Loops%20and%20Iteration/README.md) | `for`/`while`/`do-while`, nesting, `break`/`continue`, infinite loops, common mistakes | `loops_and_iteration.c` | Portable |
| 08 | Beginner | [Functions](Beginner/Module%2008%20-%20Functions/README.md) | Declaration vs definition, parameters, return values, call by value, scope, recursion | `functions.c` | Portable |
| 09 | Beginner | [Arrays](Beginner/Module%2009%20-%20Arrays/README.md) | 1-D and multi-dimensional arrays, min/max, searching, sorting, arrays and functions | `arrays.c` | Portable |
| 10 | Beginner | [Strings](Beginner/Module%2010%20-%20Strings/README.md) | Null-terminated strings, `strlen/strcpy/strcat/strcmp/strchr/strstr`, string arrays, safe handling | `strings.c` | Portable |
| 11 | Intermediate | [Advanced Functions](Intermediate/Module%2011%20-%20Advanced%20Functions/README.md) | Prototypes, call by value vs pointers, recursion kinds, `static` functions, function pointers, modules | `advanced_functions.c` | Portable |
| 12 | Intermediate | [Pointers](Intermediate/Module%2012%20-%20Pointers/README.md) | Addresses, `&`/`*`, arithmetic, NULL/void*, arrays/strings/functions, `const`, dangling/wild pointers | `pointers.c` | Portable |
| 13 | Intermediate | [Memory Management](Intermediate/Module%2013%20-%20Memory%20Management/README.md) | Stack vs heap, `malloc/calloc/realloc/free`, leaks, double free, use-after-free, fragmentation | `memory_management.c` | Portable |
| 14 | Intermediate | [Structures](Intermediate/Module%2014%20-%20Structures/README.md) | Structs, nested/array/pointer-to-struct, `->`, `typedef`, self-referential, padding and alignment | `structures.c` | Portable |
| 15 | Intermediate | [Unions and Enumerations](Intermediate/Module%2015%20-%20Unions%20and%20Enumerations/README.md) | Unions, tagged unions, enums, flags, `typedef`, practical uses | `unions_and_enumerations.c` | Portable |
| 16 | Intermediate | [Storage Classes and Scope](Intermediate/Module%2016%20-%20Storage%20Classes%20and%20Scope/README.md) | auto/static/extern/register, scopes, linkage, lifetime (two-file example) | `storage_classes_and_scope.c` | Portable |
| 17 | Intermediate | [Preprocessor Directives](Intermediate/Module%2017%20-%20Preprocessor%20Directives/README.md) | `#include`, `#define`, macros, conditional compilation, header guards, predefined macros, pitfalls | `preprocessor_directives.c` | Portable |
| 18 | Intermediate | [File Handling](Intermediate/Module%2018%20-%20File%20Handling/README.md) | `fopen/fclose`, text and binary I/O, `fseek/ftell/rewind`, `feof`, errors, file management | `file_handling.c` | Portable |
| 19 | Intermediate | [Bitwise Programming](Intermediate/Module%2019%20-%20Bitwise%20Programming/README.md) | `& | ^ ~ << >>`, masks, set/clear/toggle/check bits, bit fields, practical uses | `bitwise_programming.c` | Portable |
| 20 | Intermediate | [Data Structures Using C](Intermediate/Module%2020%20-%20Data%20Structures%20Using%20C/README.md) | ADTs, Big O, linked lists, stacks, queues, heaps, trees, hash tables, graphs, BFS/DFS | `data_structures_using_c.c` | Portable |
| 21 | Advanced | [Advanced Pointers and Memory Concepts](Advanced/Module%2021%20-%20Advanced%20Pointers%20and%20Memory%20Concepts/README.md) | Complex declarations, callbacks, `void*` generics, aliasing, alignment, memory layout, UB | `advanced_pointers_and_memory_concepts.c` | Portable |
| 22 | Advanced | [Advanced C Language Concepts](Advanced/Module%2022%20-%20Advanced%20C%20Language%20Concepts/README.md) | Translation units, linkage, conversions, overflow, `_Generic`, variadics, atomics, `_Static_assert` | `advanced_c_language_concepts.c` | Portable |
| 23 | Advanced | [Advanced Data Structures and Algorithms](Advanced/Module%2023%20-%20Advanced%20Data%20Structures%20and%20Algorithms/README.md) | AVL, red-black, B-tree, trie, hashing, graph algorithms, sorting, DP, greedy, backtracking | `advanced_data_structures_and_algorithms.c` | Portable |
| 24 | Advanced | [Advanced File and System Operations](Advanced/Module%2024%20-%20Advanced%20File%20and%20System%20Operations/README.md) | POSIX file descriptors, `open/read/write/lseek`, `stat`, directories, `errno`, environment | `advanced_file_and_system_operations.c` | POSIX |
| 25 | Advanced | [Operating System Concepts with C](Advanced/Module%2025%20-%20Operating%20System%20Concepts%20with%20C/README.md) | `fork/exec/wait`, pipes, FIFOs, shared memory, signals, pthreads, mutexes, semaphores | `operating_system_concepts_with_c.c` | POSIX |
| 26 | Advanced | [Multithreading and Concurrency](Advanced/Module%2026%20-%20Multithreading%20and%20Concurrency/README.md) | Concurrency problems, rwlocks, condition variables, producer-consumer, memory ordering, atomics | `multithreading_and_concurrency.c` | POSIX |
| 27 | Advanced | [Networking with C](Advanced/Module%2027%20-%20Networking%20with%20C/README.md) | Sockets, TCP/UDP, client-server, multi-client servers, error handling (loopback demos) | `networking_with_c.c` | POSIX |
| 28 | Advanced | [Debugging, Testing and Optimization](Advanced/Module%2028%20-%20Debugging%2C%20Testing%20and%20Optimization/README.md) | Warnings, GDB, assertions, unit tests, ASan/UBSan, Valgrind, profiling, optimization | `debugging_testing_and_optimization.c` | Portable |
| 29 | Advanced | [Build Systems and Professional Development](Advanced/Module%2029%20-%20Build%20Systems%20and%20Professional%20Development/README.md) | Static/shared libraries, Make, CMake, toolchains, cross-compilation, Git, C89-C23 | `build_systems_and_professional_development.c` | Portable |
| 30 | Advanced | [Secure C Programming](Advanced/Module%2030%20-%20Secure%20C%20Programming/README.md) | Overflows, format strings, UAF, double free, validation, CERT C, CWE, hardening | `secure_c_programming.c` | Portable |

Each module folder contains the module's `README.md` (the lesson) and the runnable `.c` source (plus extra files where a topic needs several, e.g. Modules 16, 22, 23, 28-30).

## 11. Practical Project Overview

25 projects (7 + 8 + 10), each in its own folder with `README.md`, source, build commands, a **real captured session**, input-validation notes and improvement ideas:

| Level | Project | Platform |
|---|---|---|
| Beginner | [Simple Calculator](Beginner/Projects/Simple%20Calculator/README.md) | Portable |
| Beginner | [Number Guessing Game](Beginner/Projects/Number%20Guessing%20Game/README.md) | Portable |
| Beginner | [Student Marks Calculator](Beginner/Projects/Student%20Marks%20Calculator/README.md) | Portable |
| Beginner | [Multiplication Table Generator](Beginner/Projects/Multiplication%20Table%20Generator/README.md) | Portable |
| Beginner | [ATM Simulation](Beginner/Projects/ATM%20Simulation/README.md) | Portable |
| Beginner | [Simple Banking System](Beginner/Projects/Simple%20Banking%20System/README.md) | Portable |
| Beginner | [Basic Student Record Program](Beginner/Projects/Basic%20Student%20Record%20Program/README.md) | Portable |
| Intermediate | [Student Management System](Intermediate/Projects/Student%20Management%20System/README.md) | Portable |
| Intermediate | [Library Management System](Intermediate/Projects/Library%20Management%20System/README.md) | Portable |
| Intermediate | [Contact Management System](Intermediate/Projects/Contact%20Management%20System/README.md) | Portable |
| Intermediate | [Inventory Management System](Intermediate/Projects/Inventory%20Management%20System/README.md) | Portable |
| Intermediate | [Banking System Using Structures](Intermediate/Projects/Banking%20System%20Using%20Structures/README.md) | Portable |
| Intermediate | [Linked List Implementation](Intermediate/Projects/Linked%20List%20Implementation/README.md) | Portable |
| Intermediate | [Stack and Queue Implementation](Intermediate/Projects/Stack%20and%20Queue%20Implementation/README.md) | Portable |
| Intermediate | [File-Based Employee Database](Intermediate/Projects/File-Based%20Employee%20Database/README.md) | Portable |
| Advanced | [Custom Memory Allocator](Advanced/Projects/Custom%20Memory%20Allocator/README.md) | Portable |
| Advanced | [Mini Shell](Advanced/Projects/Mini%20Shell/README.md) | POSIX only |
| Advanced | [Multithreaded File Search Utility](Advanced/Projects/Multithreaded%20File%20Search%20Utility/README.md) | POSIX only |
| Advanced | [TCP Chat Application](Advanced/Projects/TCP%20Chat%20Application/README.md) | POSIX only |
| Advanced | [HTTP Server](Advanced/Projects/HTTP%20Server/README.md) | POSIX only |
| Advanced | [Custom Data Structure Library](Advanced/Projects/Custom%20Data%20Structure%20Library/README.md) | Portable |
| Advanced | [Database Engine Fundamentals](Advanced/Projects/Database%20Engine%20Fundamentals/README.md) | Portable |
| Advanced | [File Compression Utility](Advanced/Projects/File%20Compression%20Utility/README.md) | Portable |
| Advanced | [Operating System Components](Advanced/Projects/Operating%20System%20Components/README.md) | Portable |
| Advanced | [Command-Line Text Editor](Advanced/Projects/Command-Line%20Text%20Editor/README.md) | POSIX only |

## 12. How to Navigate the Course

```
C Complete Course/
|-- README.md                      <- you are here
|-- Beginner/      README.md, Module 01..10 folders, Projects/
|-- Intermediate/  README.md, Module 11..20 folders, Projects/
|-- Advanced/      README.md, Module 21..30 folders, Projects/
`-- What To Do Next/README.md
```

Work in order. Inside each module: read the README top to bottom, open the `.c` file beside it, compile and run it, then do the exercises. Use the level README as a cheat sheet and for the completion checklist. Relative links connect all pages.

## 13. How to Compile and Execute Examples

```bash
cd "Beginner/Module 01 - Introduction to C Programming"
gcc -std=c17 -Wall -Wextra -Wpedantic introduction_to_c_programming.c -o intro
./intro                         # on Windows: intro.exe
```

| Purpose | Command |
|---|---|
| Strict warnings (default for everything) | `gcc -std=c17 -Wall -Wextra -Wpedantic file.c -o prog` |
| Debugging | `gcc -std=c17 -Wall -Wextra -g file.c -o prog` then `gdb ./prog` |
| Sanitizers (Linux/WSL/macOS) | `gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined file.c -o prog` |
| Math library | add `-lm` |
| Threads (Modules 25-26, some projects) | add `-pthread` |
| Multi-file module | list all `.c` files: `gcc ... main.c util.c -o prog` (each README shows the exact command) |

Some modules read from standard input (Modules 04, 10): the README shows the exact sample input used. Modules 18 and 24 create temporary files and delete them. Modules 24-27 need POSIX (Linux/macOS/WSL).

## 14. Recommended Learning Methodology

1. **Read actively:** predict output before running.
2. **Type the code;** do not paste it. Change values, break things, read the error.
3. **Always compile with warnings** and treat each as a bug.
4. **Do the exercises** (5 beginner + 3 intermediate + 2 challenging per module): hints, not solutions, are provided on purpose.
5. **Answer the interview questions aloud** before reading the answers.
6. **Revisit** with spaced repetition (1 day, 1 week, 1 month) and keep an error log.
7. **Build projects from a blank file** first, then compare with the provided implementation and extend it.
8. **Use the tools:** debugger, sanitizers and version control from the start.

## 15. Assessment and Self-Evaluation Strategy

- **Per module:** answer the 10+ interview questions without notes (target 80%); solve at least the 5 beginner exercises; fix all warnings.
- **Per level:** complete the level checklist and the *readiness criteria* in the level README; build the level's projects.
- **Practical test (every level):** implement from a blank file in 2 hours with no references: Beginner = menu-driven record keeper; Intermediate = linked-list-backed contact book with file persistence; Advanced = a small multithreaded or networked tool of your choice. Pass = compiles with zero warnings, runs clean under sanitizers, handles bad input.
- **Final self-test:** the 30-day revision roadmap in *What To Do Next*.

## 16. Important C Programming References

- ISO/IEC 9899 (C standard) and the public WG14 drafts: https://www.open-std.org/jtc1/sc22/wg14/
- cppreference C language and library reference: https://en.cppreference.com/w/c
- GCC documentation: https://gcc.gnu.org/onlinedocs/
- POSIX.1-2008 specification: https://pubs.opengroup.org/onlinepubs/9699919799/
- SEI CERT C Coding Standard: https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard
- CWE (Common Weakness Enumeration): https://cwe.mitre.org/
- GNU Make manual: https://www.gnu.org/software/make/manual/ | CMake docs: https://cmake.org/cmake/help/latest/
- Books: Kernighan and Ritchie, *The C Programming Language*; K. N. King, *C Programming: A Modern Approach*; Gustedt, *Modern C*; Seacord, *Effective C*; Kerrisk, *The Linux Programming Interface*.

(See [What To Do Next](What%20To%20Do%20Next/README.md) for the full annotated list.)

## 17. Course Completion Criteria

You have completed the course when **all** of the following are true:

1. All 30 modules are read, their programs run and their exercises attempted.
2. The 25 projects are built; at least 8 (some from each level) are **extended** with a feature of your own.
3. You pass each level's *readiness criteria* and the three practical tests.
4. You can compile everything you write with zero warnings and run it clean under AddressSanitizer/UBSan.
5. You can explain, with a small example each: undefined behavior, the stack vs heap, pointer arithmetic, call by value, a data race and a buffer overflow.

### Course Completion Checklist

- [ ] Module 01: Introduction to C Programming
- [ ] Module 02: Basic Syntax and Fundamentals
- [ ] Module 03: Data Types
- [ ] Module 04: Input and Output
- [ ] Module 05: Operators
- [ ] Module 06: Conditional Statements
- [ ] Module 07: Loops and Iteration
- [ ] Module 08: Functions
- [ ] Module 09: Arrays
- [ ] Module 10: Strings
- [ ] Module 11: Advanced Functions
- [ ] Module 12: Pointers
- [ ] Module 13: Memory Management
- [ ] Module 14: Structures
- [ ] Module 15: Unions and Enumerations
- [ ] Module 16: Storage Classes and Scope
- [ ] Module 17: Preprocessor Directives
- [ ] Module 18: File Handling
- [ ] Module 19: Bitwise Programming
- [ ] Module 20: Data Structures Using C
- [ ] Module 21: Advanced Pointers and Memory Concepts
- [ ] Module 22: Advanced C Language Concepts
- [ ] Module 23: Advanced Data Structures and Algorithms
- [ ] Module 24: Advanced File and System Operations
- [ ] Module 25: Operating System Concepts with C
- [ ] Module 26: Multithreading and Concurrency
- [ ] Module 27: Networking with C
- [ ] Module 28: Debugging, Testing and Optimization
- [ ] Module 29: Build Systems and Professional Development
- [ ] Module 30: Secure C Programming
- [ ] All 7 Beginner projects
- [ ] All 8 Intermediate projects
- [ ] All 10 Advanced projects
- [ ] Practical tests passed (Beginner, Intermediate, Advanced)
- [ ] Error log started and reviewed
- [ ] 30-day revision roadmap completed

## 18. What to Do After Completing the Course

Follow [What To Do Next](What%20To%20Do%20Next/README.md): revision techniques, DSA practice, portfolio projects, Linux system programming, OS development, networking/backend in C, open source contribution, reading real code, interview preparation, advanced books, websites, and 30/60/90-day roadmaps.

## 19. Verification Status and Known Limitations

This course was generated and checked in an automated build environment (Ubuntu 24.04 on x86-64, **GCC 13.3**, GNU Make 4.3, Python 3.12). What that does and does **not** prove:

**Verified by actually running it**

- **226 automated module checks and 111 project checks, all passing.** All 30 module programs (plus the extra programs in Modules 23, 28, 29, 30) and all 25 projects compile with `gcc -std=c17 -Wall -Wextra -Wpedantic` with **no warnings**, also at `-O2`; the module programs also compile as C11 and run with exit status 0. The single expected exception: at `-O2` GCC itself warns about the planted `strcpy` overflow in Module 30's intentionally vulnerable `vulnerable_examples.c`. Expected outputs in the READMEs were **captured from real runs**, not typed by hand (values that legitimately vary, such as addresses and type sizes, are noted).
- Every module program and every project was also run under **AddressSanitizer + UndefinedBehaviorSanitizer** with no reports. The intentionally buggy practice programs (Module 28 `bugs_for_sanitizers.c`, Module 30 `vulnerable_examples.c`) produce the documented reports: heap/stack overflow, use-after-free, double free, leak, signed overflow, NULL dereference, bad shift, integer-overflow-to-heap-overflow and off-by-one. Two cases are *not* expected to trigger ASan/UBSan and were not claimed to: `uninit-read` (needs Valgrind or MemorySanitizer) and `format-string` (it leaks stack values rather than corrupting memory).
- POSIX modules 24-27 ran on Linux, including real `fork`/`exec`, pipes, FIFOs, shared memory, signals, pthreads and **loopback sockets**. The threaded demos print deterministic results (checked over repeated runs).
- Projects: the allocator, key-value store (including crash and corruption recovery and a 20,000-operation randomized comparison with a model), Huffman compressor (including 300 random round trips and corrupt-file tests), file search (identical output for 1, 3 and 16 threads over 600 files), HTTP server (traversal, symlink, malformed and concurrent requests), chat server (a Python test client plus the C client), mini shell, OS simulations (checked against textbook values) and the text editor (full-screen mode driven through a pseudo-terminal). Testing found and fixed real bugs (canonical Huffman code construction, binary-file detection, signal handling in the HTTP server).
- The Module 29 `Makefile` was executed: static and shared libraries and both executables build and link as described.

**Not verified here: please be aware**

- **GDB, Valgrind and CMake were not installed** in the build environment: Module 28 and Module 29 describe their use accurately from documentation, but those commands and the provided `CMakeLists.txt` were **not executed**.
- Only **Linux** was tested. Windows (MinGW/MSYS2) and macOS were **not** tested; the portable modules should build there but outputs such as type sizes (e.g. `long` is 4 bytes on 64-bit Windows) will differ, and POSIX modules/projects need WSL on Windows.
- **No YouTube video links** are included: they could not be verified, and the course avoids unverifiable references. Documentation links are well-known, stable URLs but were **not fetched** during the build (no general internet access), so check them if one fails.
- The Advanced projects are educational implementations: the HTTP server, chat server, shell, allocator, database and editor are **not production-ready** (see the limits section in each project README).
- C23 features are described from the published standard and compiler documentation; the programs are compiled as C17.

---

## Author

**Muhammad Hamza**

## Copyright

Copyright © 2026 Muhammad Hamza.

All rights reserved.

This educational course and its original documentation and source code are authored by Muhammad Hamza.

Permission to use, modify, distribute, or commercially redistribute this material must be obtained from the author unless a separate license explicitly grants those rights.
