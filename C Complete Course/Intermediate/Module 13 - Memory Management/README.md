# Module 13: Memory Management

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Where your data lives and how long it lives is something C leaves to you. This module explains stack vs heap, storage durations, the four allocation functions, and the discipline (ownership, cleanup, checking) needed to avoid leaks and memory corruption.

## 2. Learning Objectives

By the end of this module you will be able to:

- Contrast stack and heap and the storage durations of C objects.
- Allocate, resize and free memory with `malloc`, `calloc`, `realloc`, `free`.
- Always check allocation results and use the safe `realloc` pattern.
- Identify memory leaks, double frees, use-after-free and fragmentation.
- Apply ownership rules and tools (ASan, Valgrind) to keep programs correct.

## 3. Prerequisites

Module 12 (pointers) and Module 14 basics are helpful for the growable-array example.

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to memory management

A running program uses regions of memory: code, static data, **stack** and **heap**. Memory management means deciding where objects live, how big they are and when they die. In C the language manages only automatic and static objects; heap memory is yours to request and release.

### 4.2. Stack vs heap memory

**Stack**: automatic variables and call frames; allocation is just moving the stack pointer, freed automatically when the function returns, small (often 1-8 MB), LIFO. **Heap**: memory obtained at run time with `malloc` family; lives until `free`, can be large and of run-time size, slower, can fragment, and is your responsibility.

### 4.3. Static vs automatic storage duration

C defines four storage durations. **Static**: whole program (globals, `static` locals; zero-initialized). **Automatic**: until the block exits (ordinary locals; uninitialized). **Allocated**: from `malloc` until `free`. **Thread**: per thread (`_Thread_local`).

### 4.4. Dynamic memory allocation

Declared in `<stdlib.h>`. Dynamic allocation is needed when the size is unknown at compile time, when data must outlive the creating function, or when it is large. All functions return `void *` (no cast needed in C) or `NULL` on failure.

### 4.5. malloc()

`void *malloc(size_t size)` allocates `size` bytes of **uninitialized** memory. Idiom: `T *p = malloc(n * sizeof *p);`. Check `p != NULL`. Beware `n * size` overflow for untrusted `n`.

### 4.6. calloc()

`void *calloc(size_t n, size_t size)` allocates and **zero-fills** `n*size` bytes and detects multiplication overflow (returns NULL). Zero bytes are not guaranteed to be a null pointer or 0.0 on every platform, though they are on mainstream ones.

### 4.7. realloc()

`void *realloc(void *p, size_t new_size)` resizes a block, possibly moving it. On failure it returns NULL and leaves the old block valid, so use a temporary: `tmp = realloc(p, n); if (!tmp) {handle; free(p);} else p = tmp;`. `realloc(NULL, n)` equals `malloc(n)`. Old pointers into the block become invalid after success.

### 4.8. free() and Memory allocation and deallocation

`free(p)` releases a block obtained from the allocation functions; `free(NULL)` is a no-op. Free exactly once, only pointers returned by the allocator (not interior pointers, not stack addresses). Every allocation path needs a matching free path, including error paths.

### 4.9. Memory leaks

Memory that is no longer reachable but never freed. Long-running programs slowly exhaust memory. Find with Valgrind (`--leak-check=full`) or `-fsanitize=address` (LeakSanitizer).

### 4.10. Double free and Use-after-free

**Double free**: freeing the same block twice corrupts allocator state (exploitable). **Use-after-free**: accessing memory after `free`. Both are undefined behavior. Defense: set the pointer to NULL immediately after free; define a single owner for each block.

### 4.11. Memory fragmentation

Repeated allocate/free of different sizes leaves free memory split into pieces too small to satisfy a large request (*external fragmentation*); over-sized blocks waste space (*internal*). Mitigate with pooled/arena allocators, fixed-size blocks, and by reducing churn.

### 4.12. Safe memory management practices

Check every allocation; use `sizeof *p`; use `calloc` or `memset` for zeroing; document **ownership** (who frees); free in reverse order of acquisition; null after free; one allocation/one free function pair per object type (`thing_create`/`thing_destroy`); bound all writes; test under ASan/UBSan and Valgrind.

## 5. Syntax and Rules

```c
int *p = malloc(n * sizeof *p);           if (!p) { /* handle */ }
int *z = calloc(n, sizeof *z);
int *t = realloc(p, 2 * n * sizeof *t);   if (t) p = t;
free(p);   p = NULL;
```

## 6. Practical Examples

```c
char *dup(const char *s) {
    size_t n = strlen(s) + 1;
    char *c = malloc(n);
    return c ? memcpy(c, s, n) : NULL;     /* caller owns and must free */
}
```

## 7. Source Code Explanation

The file [`memory_management.c`](memory_management.c) is the runnable companion to this README.

`demo_durations` shows static vs automatic storage. `demo_malloc_calloc` contrasts garbage vs zeroed memory. `IntVec`/`vec_push` is the standard doubling `realloc` pattern with a temporary pointer. `duplicate` documents ownership transfer. `demo_stack_vs_heap` copies a stack array to the heap. `demo_bugs_explained` describes leaks, double free, use-after-free and fragmentation without executing undefined behavior. The program is clean under `-fsanitize=address,undefined`.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic memory_management.c -o memory_management
./memory_management
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g memory_management.c -o memory_management
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined memory_management.c -o memory_management_san
./memory_management_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `memory_management.exe`; run it as `./memory_management.exe` (or `memory_management.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
automatic=1 static local calls=1 static_counter=1
automatic=1 static local calls=2 static_counter=2

=== malloc / calloc / free ===
malloc'd (after assigning): 0 1 4 9 16 
calloc'd (zeroed): 0 0 0 0 0 

=== realloc: growable array ===
  grew capacity 0 -> 2 at size 1
  grew capacity 2 -> 4 at size 3
  grew capacity 4 -> 8 at size 5
  grew capacity 8 -> 16 at size 9
contents: 10 20 30 40 50 60 70 80 90 100 

=== ownership ===
owned by the caller

=== stack vs heap ===
stack array is freed automatically; heap array lives until free(): heap[3]=4
stack: fast, small, automatic, LIFO | heap: large, manual, flexible lifetime, slower

=== classic bugs (explained, intentionally NOT executed) ===
memory leak      : malloc without free; the pointer is lost when it goes out of scope
double free      : free(p); free(p);  -> undefined behavior, can corrupt the allocator
use-after-free   : free(p); p[0] = 1;  -> undefined behavior; set p = NULL after free
buffer overflow  : writing past n bytes of a malloc(n) block
fragmentation    : many small alloc/free cycles leave unusable gaps between live blocks
free(NULL) is allowed and does nothing: the safe way to clean up optional pointers
```

## 10. Common Mistakes

**1. Not checking malloc's result**  
NULL dereference on failure.

**2. `p = realloc(p, n)`**  
On failure the original block leaks. Use a temporary.

**3. Wrong size `malloc(sizeof p)`**  
That is the size of the pointer. Use `sizeof *p`.

**4. Forgetting `free` on an error path**  
Classic leak: use a single cleanup label.

**5. Freeing stack memory or an interior pointer**  
Undefined behavior.

## 11. Best Practices

- Write `malloc(n * sizeof *p)`.
- Check every allocation.
- Pair every allocation with one owner and one free.
- Null the pointer after free.
- Use sanitizers and Valgrind in CI.
- Prefer stack/static memory when size and lifetime are known.

## 12. Practice Exercises

### Beginner (5)

1. Allocate an array of N ints, fill it, print it and free it.
   *Hint: Check NULL.*
2. Use `calloc` to count letter frequencies.
   *Hint: 26 counters.*
3. Duplicate a string with `malloc`.
   *Hint: Include the terminator.*
4. Show the difference between `malloc` and `calloc` output.
   *Hint: Print uninitialized memory only to explain, not rely on it.*
5. Write a program that deliberately leaks, then detect it with ASan.
   *Hint: `-fsanitize=address`.*

### Intermediate (3)

6. Implement a growable string buffer that appends with doubling `realloc`.
   *Hint: Keep length and capacity.*
7. Allocate a 2-D matrix in one block and free it.
   *Hint: `a[r*cols+c]`.*
8. Write `read_line` returning a malloc'd string of any length.
   *Hint: Grow while reading.*

### Challenging (2)

9. Write a simple arena (bump) allocator: one big block, `arena_alloc`, `arena_reset`.
   *Hint: Align to 16.*
10. Detect integer overflow in `n * size` before calling `malloc` and write `xmalloc_array`.
   *Hint: Check `n > SIZE_MAX / size`.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Stack vs heap?
2. What does malloc return on failure?
3. malloc vs calloc?
4. Why is `p = realloc(p,n)` wrong?
5. What is a memory leak?
6. What is a double free?
7. Is `free(NULL)` safe?
8. What is use-after-free?
9. How do you find leaks?
10. Why `sizeof *p`?

### Answers

1. Stack is automatic and LIFO; heap is manual with flexible lifetime.
2. NULL.
3. calloc zeroes and checks the multiplication.
4. Loses `p` if realloc fails.
5. Allocated memory with no remaining way to free it.
6. Freeing the same pointer twice: undefined behavior.
7. Yes.
8. Accessing memory after it has been freed.
9. Valgrind or AddressSanitizer/LeakSanitizer.
10. Stays correct if the pointer type changes.

## 14. Quick Revision

- Stack automatic, heap manual.
- malloc uninitialized, calloc zeroed.
- Use a temp pointer with realloc.
- Free once, null after free.
- Define ownership.
- ASan/Valgrind find leaks and misuse.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
