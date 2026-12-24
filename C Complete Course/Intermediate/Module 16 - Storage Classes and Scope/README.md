# Module 16: Storage Classes and Scope

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Two ideas decide how a name behaves: its **storage duration** (how long the object lives) and its **linkage/scope** (where the name is visible). Storage-class specifiers (`auto`, `static`, `extern`, `register`) let you control both. This module uses two source files so you can see linkage in action.

## 2. Learning Objectives

By the end of this module you will be able to:

- Explain automatic, static, external and register storage classes.
- Distinguish block, function, file and prototype scope.
- Explain internal and external linkage across translation units.
- Predict the lifetime of any variable.
- Use `static` and `extern` correctly in multi-file programs.

## 3. Prerequisites

Modules 08, 12, 13 (functions, pointers, dynamic memory).

## 4. Detailed Conceptual Explanation

### 4.1. Automatic storage class

`auto` is the default for variables declared inside a block, so it is almost never written. Automatic objects are created when execution enters the block and destroyed when it leaves; they are uninitialized unless you initialize them, and a new object exists for every recursive call. (In C23 `auto` also enables type inference, which is a different feature.)

### 4.2. Static storage class

`static` has two effects. On a **local** variable it changes the lifetime to the whole program: it is initialized once (to zero by default, otherwise to a constant expression) and keeps its value between calls (`next_id`). On a **file-scope** variable or function it gives **internal linkage**: the name is private to the translation unit.

### 4.3. External storage class

`extern` declares that an object or function is defined elsewhere (another file or later in this one). File-scope names without `static` already have external linkage. Put `extern int shared_counter;` in a header and define `int shared_counter = 10;` in exactly one `.c` file. An `extern` declaration allocates no storage.

### 4.4. Register storage class

`register` is a hint to keep a variable in a CPU register. Modern compilers ignore it and allocate registers better than humans. The only guaranteed language effect: you cannot take the address of a `register` object. Historical, rarely used; removed in C++17 but still valid in C.

### 4.5. Local and global scope, Block scope, File scope and Function scope

**Block scope**: from the declaration to the end of the enclosing `{ }` (including `for` loop variables). **File scope**: declared outside every function; visible from the declaration to the end of the file. **Function scope**: applies only to *labels* (`goto done;`), visible in the entire function. **Function prototype scope**: parameter names in a prototype. An inner declaration *shadows* an outer one with the same name; avoid it (`-Wshadow`).

### 4.6. Linkage

**External linkage**: the same name in different translation units refers to the same object/function. **Internal linkage** (`static` at file scope): the name refers to the same entity only within the one file. **No linkage**: block-scope locals. Linkage is resolved by the linker; two external definitions of the same name cause a *multiple definition* link error.

### 4.7. Lifetime of variables

Automatic: block entry to exit. Static (including `static` locals and globals): program start to end. Allocated: `malloc` to `free`. Thread-local: thread start to end. Using an object outside its lifetime (e.g. via a pointer to a dead local) is undefined behavior.

## 5. Syntax and Rules

```c
static int counter;                 /* file scope, internal linkage */
int shared;                         /* file scope, external linkage (define once) */
extern int shared;                  /* declaration in a header or other file */
void f(void){ static int calls; calls++; }   /* persists between calls */
```
Table:

| Specifier | Where | Lifetime | Linkage |
|---|---|---|---|
| (none)/auto | block | block | none |
| static | block | program | none |
| static | file | program | internal |
| (none)/extern | file | program | external |
| register | block | block | none |

## 6. Practical Examples

```c
int next_id(void) { static int id = 100; return ++id; }   /* 101, 102, 103 ... */
```

## 7. Source Code Explanation

The file [`storage_classes_and_scope.c`](storage_classes_and_scope.c) is the runnable companion to this README.

`storage_classes_and_scope.c` defines the external `shared_counter` and a *private* `file_private`; `storage_classes_other.c` defines its **own** separate `file_private` and a function that modifies `shared_counter` through the `extern` declaration in `storage_classes.h`. `main` shows automatic locals, a static-local ID generator, the `register` hint, shadowing in nested blocks, a `goto` to a label (function scope) and cross-file external vs internal linkage.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic storage_classes_and_scope.c storage_classes_other.c -o storage_classes_and_scope
./storage_classes_and_scope
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g storage_classes_and_scope.c storage_classes_other.c -o storage_classes_and_scope
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined storage_classes_and_scope.c storage_classes_other.c -o storage_classes_and_scope_san
./storage_classes_and_scope_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `storage_classes_and_scope.exe`; run it as `./storage_classes_and_scope.exe` (or `storage_classes_and_scope.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== automatic and register ===
automatic local a=5 (new object each call, uninitialized unless set)
automatic local a=5 (new object each call, uninitialized unless set)
register hint value=10 (you cannot write &fast: that is the only real language effect)

=== static local ===
next_id: 101 102 103

=== external linkage (shared across files) ===
shared_counter before=10
after two bump_counter() calls from the other file: 12

=== internal linkage ===
file_private=1 here; the other file has its OWN 'file_private' = 777 (separate objects)

=== scope ===
outer x=1
inner x=2 (shadows outer)
loop variable i has block scope of the for statement: i=0
outer x again=1
label 'done' reached (function scope)

=== lifetime summary ===
automatic: block | static & extern: whole program | allocated: malloc..free | thread-local: per thread
```

## 10. Common Mistakes

**1. Defining a global in a header**  
Every including file defines it: multiple-definition link error. Declare `extern` in the header, define once in a `.c`.

**2. Returning the address of an automatic variable**  
It dies at return: dangling pointer. Use `static`, heap or a caller buffer.

**3. Assuming locals start at zero**  
Only static/global objects are zero-initialized.

**4. Shadowing by accident**  
An inner `x` hides the outer one: enable `-Wshadow`.

**5. Overusing globals**  
Hidden coupling; prefer parameters and `static` file-private state.

## 11. Best Practices

- Make everything file-private `static` unless it must be shared.
- Declare shared names `extern` in one header and define once.
- Prefer function parameters over globals.
- Initialize automatic variables.
- Avoid `register`; let the compiler decide.
- Compile with `-Wshadow`.

## 12. Practice Exercises

### Beginner (5)

1. Write a function that counts how many times it was called using a `static` local.
   *Hint: `static int calls`.*
2. Show that a local `int x;` is uninitialized and a static one is zero.
   *Hint: Print both (explain why only for teaching).*
3. Declare a global and use it from two functions.
   *Hint: File scope.*
4. Show shadowing with a nested block.
   *Hint: Same name, inner value.*
5. Try to take the address of a `register` variable and read the error.
   *Hint: `&fast`.*

### Intermediate (3)

6. Split a counter module into `counter.c`/`counter.h` with a file-private `static` counter.
   *Hint: Expose `inc()` and `get()`.*
7. Create two files each with `static int x`; prove they are separate objects.
   *Hint: Print both.*
8. Make a function return a pointer to a `static` buffer and discuss the thread-safety problem.
   *Hint: Two calls overwrite each other.*

### Challenging (2)

9. Cause a multiple-definition link error on purpose and fix it three different ways.
   *Hint: `extern`, `static`, move definition.*
10. Write a recursive function using a `static` variable to track depth and explain the risk in multithreaded code.
   *Hint: Use `_Thread_local` as an alternative.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does `static` mean for a local variable?
2. What does `static` mean at file scope?
3. What does `extern` do?
4. Are automatic variables initialized?
5. Default initial value of static objects?
6. What is the effect of `register`?
7. What is function scope?
8. Define internal vs external linkage.
9. How can a global in a header break linking?
10. Which storage duration does `malloc` memory have?

### Answers

1. Program-long lifetime, initialized once.
2. Internal linkage.
3. Declares an entity defined elsewhere.
4. No.
5. Zero.
6. A hint; you can't take the object's address.
7. Only for labels.
8. Name visible only within the translation unit vs across units.
9. Multiple definitions.
10. Allocated: until `free`.

## 14. Quick Revision

- auto: block lifetime. static: program lifetime.
- `static` at file scope = private to the file.
- `extern` declares, one `.c` file defines.
- `register`: hint only, no `&`.
- Labels have function scope.
- Static objects zero-initialize; automatic ones don't.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
