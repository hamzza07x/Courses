# Module 01: Introduction to C Programming

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

This module answers the questions every learner has on day one: what a program is, why C exists, how your source text becomes something the CPU can run, and how to install the tools. C (1972) still powers operating systems, databases, embedded firmware and language runtimes, and learning it teaches you how computers actually work.

## 2. Learning Objectives

By the end of this module you will be able to:

- Define *programming*, *source code*, *compiler* and *executable* in your own words.
- Explain the history of C and where it is used today.
- Compare C with C++, Java and Python on execution model and memory management.
- Install GCC (Linux, macOS, Windows via MinGW-w64/MSYS2 or WSL) and set up VS Code.
- Write, compile and run a first C program from the command line.
- Identify every part of a minimal C program and name the four stages of compilation.

## 3. Prerequisites

None. You need a computer, a text editor, and curiosity. No earlier programming experience is assumed.

## 4. Detailed Conceptual Explanation

### 4.1. What is programming?

**Programming** is writing precise instructions that a computer executes. A computer follows instructions literally, so a program must state every step unambiguously. The text you write is **source code**; a tool translates it into machine instructions the CPU understands.

### 4.2. What is the C programming language?

**C** is a general-purpose, procedural, statically typed, compiled language. It gives direct access to memory through pointers and maps closely to machine operations, yet it is portable because the same source can be compiled for many CPUs. It is standardized by ISO/IEC (C89/C90, C99, C11, C17, C23).

### 4.3. History and evolution of C

Dennis Ritchie created C at Bell Labs around 1972, evolving it from B (Ken Thompson) to rewrite Unix. *The C Programming Language* (Kernighan & Ritchie, 1978) defined 'K&R C'. ANSI standardized it in 1989 (C89, adopted by ISO as C90). **C99** added `//` comments, `long long`, `stdint.h`, variable-length arrays, mixed declarations. **C11** added threads, atomics, `_Generic`, `_Static_assert`. **C17** is a bug-fix release of C11. **C23** adds `bool`/`true`/`false` as keywords, `nullptr`, `typeof`, `#embed`, and binary literals, among other changes.

### 4.4. Features and applications of C

**Features:** small core language, fast compiled code, direct memory access, portability, a tiny runtime, easy interop with assembly and other languages. **Applications:** operating-system kernels (Linux, parts of Windows/macOS), embedded firmware, device drivers, databases (SQLite, PostgreSQL), language interpreters (CPython), network software, game engines, compilers.

### 4.5. C vs C++ vs Java vs Python

| | C | C++ | Java | Python |
|---|---|---|---|---|
| Paradigm | procedural | multi-paradigm, OOP | OOP | multi-paradigm |
| Execution | compiled to native | compiled to native | bytecode on JVM (JIT) | interpreted bytecode |
| Memory | manual | manual + RAII | garbage collected | refcount + GC |
| Typing | static | static | static | dynamic |
| Speed of dev | slow | medium | medium | fast |
| Speed at run time | very fast | very fast | fast | slow |

C++ began as 'C with Classes' but is a **different language**: valid C is not always valid C++ (e.g. implicit `void*` conversion, `new` is not a keyword in C).

### 4.6. Compiler vs interpreter

A **compiler** translates the whole program ahead of time into machine code (GCC, Clang). An **interpreter** reads and executes source or bytecode step by step (CPython). Compiled programs usually run faster and are checked for many errors before running; interpreted programs start instantly and are easier to experiment with. C is normally compiled.

### 4.7. How C programs work

Source (`.c`) -> **preprocessor** (expands `#include`, `#define`) -> **compiler** (produces assembly) -> **assembler** (produces object file `.o`) -> **linker** (combines objects and libraries into an executable). At run time the OS loads the executable, creates a process and calls `main`. The `gcc` command drives all four steps: use `gcc -E`, `-S`, `-c` to stop after a stage.

### 4.8. Introduction to GCC compiler

**GCC** (GNU Compiler Collection) is the most widely used free C compiler. Useful flags: `-std=c17` (language standard), `-Wall -Wextra -Wpedantic` (warnings), `-g` (debug info), `-O2` (optimize), `-o name` (output file). Check the version with `gcc --version`.

### 4.9. Installing GCC, MinGW and setting up VS Code

**Linux (Debian/Ubuntu):** `sudo apt install build-essential gdb`. **macOS:** `xcode-select --install` (provides Clang; `gcc` is an alias) or Homebrew `brew install gcc`. **Windows:** install **MinGW-w64** through **MSYS2** (https://www.msys2.org), then in the MSYS2 UCRT64 shell run `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb`, and add `C:\msys64\ucrt64\bin` to PATH. Alternatively install **WSL** and use the Linux steps. **VS Code:** install it, then the *C/C++* extension from Microsoft; open your folder, create `hello.c`, and use the integrated terminal (`Ctrl+``) to compile. Verify with `gcc --version`.

### 4.10. Writing and executing your first C program

Create `hello.c`, compile with `gcc -std=c17 -Wall -Wextra hello.c -o hello`, run `./hello` (Linux/macOS) or `hello.exe` (Windows). If nothing prints, check you saved the file and that `main` returns normally.

### 4.11. Structure of a C program

1. **Documentation comments**. 2. **Preprocessor directives** (`#include`, `#define`). 3. **Global declarations**. 4. **`main` function** - the entry point. 5. **Other functions**. Every statement ends with `;`, blocks use `{ }`.

### 4.12. Compilation and execution process

Compilation happens on your machine once; execution happens each time you run the binary. Errors are of three kinds: **syntax/compile errors** (the compiler rejects), **link errors** (missing definitions), and **run-time errors** (crash or wrong results). Warnings are not errors, but treat them as bugs.

## 5. Syntax and Rules

```c
#include <stdio.h>          /* directive: header with printf */

int main(void)              /* return type, name, parameter list */
{
    printf("Hello\n");      /* statement ending with ; */
    return 0;               /* exit status: 0 = success */
}
```
- `main` must exist exactly once in a hosted program; it returns `int`.
- `void` in `main(void)` means 'no parameters' (in C, `main()` leaves parameters unspecified).
- Strings use double quotes `"..."`; characters use single quotes `'a'`.
- C is case-sensitive: `Main` is not `main`.

## 6. Practical Examples

**Example 1 - smallest valid program**
```c
int main(void) { return 0; }
```
**Example 2 - hello world**
```c
#include <stdio.h>
int main(void) { puts("Hello, C world!"); return 0; }
```
**Example 3 - inspect each build stage**
```bash
gcc -E hello.c -o hello.i   # preprocess only
gcc -S hello.c -o hello.s   # compile to assembly
gcc -c hello.c -o hello.o   # assemble to object file
gcc hello.o -o hello        # link
```

## 7. Source Code Explanation

The file [`introduction_to_c_programming.c`](introduction_to_c_programming.c) is the runnable companion to this README.

The file has five demos. `demo_hello` is the first program. `demo_environment` prints compiler-defined facts (`__STDC_VERSION__`, `__FILE__`, `__LINE__`, `CHAR_BIT`, `INT_MAX`) so you can see which standard you compiled with. `demo_pipeline` lists the four build stages. `demo_first_computation` introduces variables, a function and `printf` formatting. `demo_comparison` prints the language comparison table. `main` calls each and returns 0.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic introduction_to_c_programming.c -o introduction_to_c_programming
./introduction_to_c_programming
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g introduction_to_c_programming.c -o introduction_to_c_programming
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined introduction_to_c_programming.c -o introduction_to_c_programming_san
./introduction_to_c_programming_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `introduction_to_c_programming.exe`; run it as `./introduction_to_c_programming.exe` (or `introduction_to_c_programming.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== Demo 1: first program ===
Hello, C world!

=== Demo 2: facts the compiler gives us ===
__STDC_VERSION__ = 201710L
__FILE__ = introduction_to_c_programming.c
__LINE__ = 28
CHAR_BIT = 8 bits per byte on this system
INT_MAX  = 2147483647

=== Demo 3: compilation pipeline ===
1. Preprocessing : handles #include/#define  (gcc -E)
2. Compilation   : C text -> assembly        (gcc -S)
3. Assembly      : assembly -> object file   (gcc -c)
4. Linking       : objects + libraries -> executable

=== Demo 4: a tiny computation ===
20 + 22 = 42

=== Demo 5: C vs C++ vs Java vs Python (summary) ===
Language | Execution model            | Memory management     
C        | compiled to machine code   | manual (malloc/free)  
C++      | compiled to machine code   | manual + RAII         
Java     | bytecode on the JVM (JIT)  | garbage collected     
Python   | interpreted bytecode       | ref count + GC        
```

## 10. Common Mistakes

**1. Forgetting the semicolon**  
`printf("hi")` without `;` gives *expected ';' before ...* at the NEXT line. Read the line above the reported one.

**2. `#include <studio.h>`**  
A typo in a header name gives *No such file or directory*. The header is `stdio.h`.

**3. Using `void main()`**  
Not portable standard C for hosted systems. Use `int main(void)` and return an integer.

**4. Running the .c file instead of the executable**  
Source is text. Compile first, then run the produced binary.

**5. Ignoring warnings**  
Many warnings (uninitialized variables, wrong format specifier) point to real bugs. Always compile with `-Wall -Wextra -Wpedantic`.

## 11. Best Practices

- Always compile with `-std=c17 -Wall -Wextra -Wpedantic` while learning.
- Keep one small program per file and compile after every few lines.
- Use `int main(void)` and return 0 explicitly.
- Read compiler messages top-down: fix the first error first.
- Use version control (Git) from the first day.

## 12. Practice Exercises

### Beginner (5)

1. Write a program that prints your name and your city on separate lines.
   *Hint: Two printf calls or one with \n.*
2. Print a 5-line box of asterisks.
   *Hint: Use puts for each row.*
3. Compile your program with -E and inspect how many lines the preprocessed output has.
   *Hint: `gcc -E file.c | wc -l`.*
4. Deliberately remove a semicolon, read the error, and fix it.
   *Hint: The message line may be the NEXT line.*
5. Print `__DATE__` and `__TIME__` of compilation.
   *Hint: Both are predefined macros expanded to string literals.*

### Intermediate (3)

6. Compile a program to an object file and then link it as two separate commands.
   *Hint: `-c` then link.*
7. Compare the size of the executable built with `-O0` and `-O2`, with and without `-s`.
   *Hint: `ls -l` or `wc -c`.*
8. Write a program that prints the standard version name (C89/C99/C11/C17/C23) using `__STDC_VERSION__`.
   *Hint: Compare against 199901L, 201112L, 201710L, 202311L.*

### Challenging (2)

9. Read the assembly produced by `gcc -S` for `int add(int a,int b){return a+b;}` at -O0 and -O2 and explain the difference.
   *Hint: Look for `add`/`lea` and stack usage.*
10. Install MinGW-w64 or WSL (whichever you lack) and prove both toolchains compile the same program; report any output differences.
   *Hint: Mention line endings and `.exe`.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Is C compiled or interpreted?
2. What are the four stages of compilation?
3. What does `main` returning 0 mean?
4. What is the difference between `int main()` and `int main(void)` in C?
5. Who created C and why?
6. Why is C called a middle-level language?
7. Is C a subset of C++?
8. What does `-Wall` do and does it enable all warnings?
9. What is the linker's job?
10. What is the difference between a compile error and a run-time error?

### Answers

1. Normally compiled to native machine code ahead of time; interpreters for C exist but are unusual.
2. Preprocessing, compilation to assembly, assembly to object code, linking.
3. Successful termination; non-zero signals failure to the calling shell/OS.
4. `main(void)` declares no parameters; `main()` leaves the parameter list unspecified in C (pre-C23).
5. Dennis Ritchie at Bell Labs, to rewrite the Unix operating system portably.
6. It combines high-level constructs with low-level memory and hardware access.
7. No. They diverged; some valid C code is invalid C++ or has a different meaning.
8. It enables a common set of warnings, not literally all; add -Wextra, -Wpedantic.
9. To combine object files and libraries, resolve external symbols, and produce the executable.
10. Compile errors stop the build; run-time errors happen while the program runs (crash, wrong result).

## 14. Quick Revision

- C is compiled, procedural, statically typed, low-level and portable.
- Pipeline: preprocess, compile, assemble, link.
- `int main(void)` is the entry point; return 0 on success.
- Use `-std=c17 -Wall -Wextra -Wpedantic`.
- C and C++ are different languages.
- GCC on Windows means MinGW-w64/MSYS2 or WSL.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [GCC manual](https://gcc.gnu.org/onlinedocs/gcc/)
- [MSYS2 installer and documentation](https://www.msys2.org/)
- [VS Code C/C++ docs](https://code.visualstudio.com/docs/languages/cpp)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
