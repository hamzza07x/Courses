# Module 17: Preprocessor Directives

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Before the compiler sees your code, the **preprocessor** rewrites it: it includes files, expands macros and removes disabled code. Understanding this text-level stage explains many mysterious compile errors and lets you write portable, configurable code.

## 2. Learning Objectives

By the end of this module you will be able to:

- Describe what the preprocessor does and how to inspect its output (`gcc -E`).
- Use `#include`, `#define`, `#undef`.
- Write object-like and function-like macros safely.
- Use conditional compilation and header guards.
- Use predefined macros and the `#`/`##` operators.
- Recognize and avoid macro pitfalls.

## 3. Prerequisites

Modules 02, 05, 08 (basic syntax, operators, functions).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to the preprocessor

The preprocessor is the first translation phase. It operates on **text/tokens**, knows nothing about types or scope, and handles lines starting with `#`. View its output with `gcc -E file.c`. Directives: `#include`, `#define`, `#undef`, `#if/#ifdef/#ifndef/#elif/#else/#endif`, `#error`, `#pragma`, `#line`.

### 4.2. #include

`#include <stdio.h>` searches the system header directories; `#include "mine.h"` searches the current directory first, then the system paths. The directive is replaced by the file's contents. Add search paths with `-I dir`.

### 4.3. #define, Macros, Object-like macros

`#define NAME replacement` replaces each token `NAME` with the replacement text. Object-like macros are symbolic constants (`#define PI 3.14159`). They have no type or scope and are not visible to the debugger; prefer `const`/`enum` unless a preprocessor constant is required (array sizes in C89, `#if` tests).

### 4.4. Function-like macros and Parameterized macros

`#define SQUARE(x) ((x) * (x))` takes parameters. Parenthesize every parameter use and the whole body. `#` stringizes (`#x` -> `"x"`), `##` pastes tokens (`a##b`), `__VA_ARGS__` supports variadic macros (C99). A function-like macro is only expanded when its name is followed by `(`.

### 4.5. #undef

`#undef NAME` removes a macro definition so you can redefine it or avoid clashes. Redefining a macro with a different body without `#undef` is an error/warning.

### 4.6. Conditional compilation, #ifdef, #ifndef, #if, #else, #elif and #endif

Include or exclude code at compile time: `#ifdef X` (defined), `#ifndef X` (not defined), `#if EXPR` (integer constant expression, can use `defined(X)`), with `#elif`, `#else`, `#endif`. Use for platform differences (`#ifdef _WIN32`), debug builds (`-DDEBUG`), and feature switches. Keep conditionals few: each doubles the configurations to test.

### 4.7. Header guards

Prevent a header from being processed twice: `#ifndef MY_H` / `#define MY_H` / ... / `#endif`. `#pragma once` is a widely supported non-standard alternative. Without guards, repeated type definitions cause redefinition errors.

### 4.8. Predefined macros

`__FILE__`, `__LINE__`, `__DATE__`, `__TIME__`, `__STDC__`, `__STDC_VERSION__`, `__STDC_HOSTED__`; `__func__` is a predefined **identifier** (not a macro). Compiler/platform macros such as `__GNUC__`, `_WIN32`, `__linux__` are extensions: see `gcc -dM -E - < /dev/null`.

### 4.9. Macro pitfalls

1) Missing parentheses (`x*x` with `2+3`). 2) **Multiple evaluation** of arguments (`SQUARE(i++)`). 3) A trailing semicolon in the macro. 4) Multi-statement macros that break `if/else` (wrap in `do { ... } while (0)`). 5) No type checking and unreadable error messages. 6) Name clashes (macros ignore scope): use UPPER_CASE. 7) Expanding to different things in different files. Prefer `static inline` functions when possible.

## 5. Syntax and Rules

```c
#define PI 3.14159
#define SQUARE(x) ((x) * (x))
#define STR(x) #x                 /* "x" */
#define GLUE(a, b) a##b
#define LOG(fmt, ...) printf(fmt "\n", __VA_ARGS__)
#ifndef FEATURE
#define FEATURE 1
#endif
#if defined(_WIN32)
...
#endif
```
Command line: `gcc -DDEBUG_LEVEL=2 -E file.c`.

## 6. Practical Examples

```c
#define SWAP(t, a, b) do { t tmp = (a); (a) = (b); (b) = tmp; } while (0)
```

## 7. Source Code Explanation

The file [`preprocessor_directives.c`](preprocessor_directives.c) is the runnable companion to this README.

The program defines constants and macros, uses stringizing and token pasting to declare `var1`, a variadic `LOG` macro, `#if/#elif/#else` to pick a `TRACE` implementation from `DEBUG_LEVEL`, platform detection, `#undef`/redefine, predefined macros, and demonstrates two pitfalls: a badly parenthesized macro and a double-evaluating macro (`SQUARE(counted(4))` calls the function twice). Run it again with `-DDEBUG_LEVEL=2` and `-DDEBUG_LEVEL=0` to see the different expansions.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic preprocessor_directives.c -o preprocessor_directives
./preprocessor_directives
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g preprocessor_directives.c -o preprocessor_directives
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined preprocessor_directives.c -o preprocessor_directives_san
./preprocessor_directives_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `preprocessor_directives.exe`; run it as `./preprocessor_directives.exe` (or `preprocessor_directives.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== object-like and function-like macros ===
PI=3.14159 MAX_ITEMS=10 SQUARE(5)=25 MAX(3,8)=8
STR(hello world) -> "hello world", STR(MAX_ITEMS) -> "MAX_ITEMS" (not expanded!)
CONCAT(var,1) created variable var1 = 42
[preprocessor_directives.c:56] variadic macro with 2 args: ok

=== conditional compilation ===
trace (level 1): this line depends on DEBUG_LEVEL
DEBUG_LEVEL=1, platform=Linux, TEMP_LIMIT=75

=== predefined macros ===
__FILE__=preprocessor_directives.c __LINE__=63 __DATE__=Dec 23 2026 __TIME__=09:43:57
__STDC__=1 __STDC_VERSION__=201710L __func__=main

=== macro pitfalls ===
BAD_SQUARE(2+3) = 11 (expands to 2+3*2+3), correct SQUARE(2+3) = 25
SQUARE(counted(4)) = 16 but counted() ran 2 times
Prefer 'static inline' functions: typed, evaluated once, debuggable.
Header guards (#ifndef X_H / #define X_H / #endif or #pragma once) prevent double inclusion, see storage_classes.h in Module 16.
```

## 10. Common Mistakes

**1. Missing parentheses**  
`#define DOUBLE(x) x+x` breaks `3*DOUBLE(2)`.

**2. Passing expressions with side effects**  
`MAX(i++, j++)` increments twice.

**3. Semicolon after a macro definition**  
Becomes part of the expansion.

**4. Forgetting header guards**  
Redefinition errors.

**5. Macro names matching variable names**  
Surprising replacements everywhere.

## 11. Best Practices

- UPPER_CASE macro names.
- Parenthesize parameters and the entire body.
- Prefer `const`, `enum`, `static inline` over macros.
- Use `do { } while (0)` for multi-statement macros.
- Always use header guards.
- Inspect results with `gcc -E`.

## 12. Practice Exercises

### Beginner (5)

1. Define a macro for the area of a circle and use it.
   *Hint: Parenthesize.*
2. Write MAX and MIN macros.
   *Hint: Ternary.*
3. Use `__LINE__` and `__FILE__` in a debug print.
   *Hint: Predefined.*
4. Make a `DEBUG` switch with `#ifdef`.
   *Hint: `-DDEBUG`.*
5. Show the preprocessed output of a tiny program with `gcc -E`.
   *Hint: Count lines.*

### Intermediate (3)

6. Write `ARRAY_LEN(a)` and explain why it fails on pointers.
   *Hint: `sizeof a / sizeof a[0]`.*
7. Create a header with guards and include it twice to prove the guard works.
   *Hint: Add `#error` to test.*
8. Write `ASSERT(cond)` that prints file/line and aborts.
   *Hint: Use `#cond`.*

### Challenging (2)

9. Implement an X-macro table that generates both an enum and a string table.
   *Hint: `#define COLORS(X) X(RED) X(GREEN)`.*
10. Write a `LOG(level, fmt, ...)` macro that compiles to nothing in release builds but still type-checks the format.
   *Hint: `if (0) printf(...)` trick.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does the preprocessor do?
2. `<file.h>` vs `"file.h"`?
3. Why parenthesize macro arguments?
4. What is multiple evaluation?
5. What is a header guard?
6. What do `#` and `##` do?
7. Are macros type-safe?
8. How do you define a macro from the command line?
9. Why `do { } while (0)` in macros?
10. Is `__func__` a macro?

### Answers

1. Text-level transformations before compilation: includes, macros, conditionals.
2. System path search vs current directory first.
3. To preserve precedence after textual substitution.
4. Macro argument appears several times so side effects repeat.
5. `#ifndef/#define/#endif` wrapper preventing double inclusion.
6. Stringize and token-paste.
7. No.
8. `-DNAME=value`.
9. Makes a multi-statement macro behave as one statement.
10. No, it is a predefined identifier.

## 14. Quick Revision

- Preprocessor = text substitution before compilation.
- Parenthesize everything; beware multiple evaluation.
- Use header guards.
- `#if` for platform/debug options.
- `gcc -E` shows the truth.
- Prefer `static inline`/`const`/`enum`.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
