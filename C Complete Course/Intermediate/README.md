# Intermediate Level: Modules 11-20

> Pointers, dynamic memory, structures, files, bits and the classic data structures.

## 1. Introduction

This is where C becomes C. You will master pointers and manual memory management, model real data with structures, unions and enums, control storage and linkage, use the preprocessor, persist data in files, manipulate bits and implement the standard data structures from scratch. The skills here are what employers and exam questions mean by "knowing C". Estimated effort: 8-10 weeks at 8-10 hours per week.

## 2. Modules 11-20 Overview

| # | Module | Main topics | Platform |
|---|---|---|---|
| 11 | [Advanced Functions](Module%2011%20-%20Advanced%20Functions/README.md) | Prototypes, call by value vs pointers, recursion kinds, `static` functions, function pointers, modules | Portable |
| 12 | [Pointers](Module%2012%20-%20Pointers/README.md) | Addresses, `&`/`*`, arithmetic, NULL/void*, arrays/strings/functions, `const`, dangling/wild pointers | Portable |
| 13 | [Memory Management](Module%2013%20-%20Memory%20Management/README.md) | Stack vs heap, `malloc/calloc/realloc/free`, leaks, double free, use-after-free, fragmentation | Portable |
| 14 | [Structures](Module%2014%20-%20Structures/README.md) | Structs, nested/array/pointer-to-struct, `->`, `typedef`, self-referential, padding and alignment | Portable |
| 15 | [Unions and Enumerations](Module%2015%20-%20Unions%20and%20Enumerations/README.md) | Unions, tagged unions, enums, flags, `typedef`, practical uses | Portable |
| 16 | [Storage Classes and Scope](Module%2016%20-%20Storage%20Classes%20and%20Scope/README.md) | auto/static/extern/register, scopes, linkage, lifetime (two-file example) | Portable |
| 17 | [Preprocessor Directives](Module%2017%20-%20Preprocessor%20Directives/README.md) | `#include`, `#define`, macros, conditional compilation, header guards, predefined macros, pitfalls | Portable |
| 18 | [File Handling](Module%2018%20-%20File%20Handling/README.md) | `fopen/fclose`, text and binary I/O, `fseek/ftell/rewind`, `feof`, errors, file management | Portable |
| 19 | [Bitwise Programming](Module%2019%20-%20Bitwise%20Programming/README.md) | `& | ^ ~ << >>`, masks, set/clear/toggle/check bits, bit fields, practical uses | Portable |
| 20 | [Data Structures Using C](Module%2020%20-%20Data%20Structures%20Using%20C/README.md) | ADTs, Big O, linked lists, stacks, queues, heaps, trees, hash tables, graphs, BFS/DFS | Portable |

## 3. Pointer and Memory Management Revision

**The five facts that prevent most bugs**

1. A pointer holds an address of a particular *type*; `p + 1` moves by `sizeof *p` bytes; stay inside the array.
2. Initialize every pointer (object address or `NULL`); check for `NULL` before dereferencing results of `malloc`, `fopen`, `strchr`, `strstr`.
3. Every `malloc`/`calloc`/`realloc` needs **exactly one** `free`; set the pointer to `NULL` afterwards.
4. `p = realloc(p, n)` leaks on failure: use a temporary pointer.
5. Never return the address of a local variable; document **who owns** each allocation.

| Situation | Pattern |
|---|---|
| Allocate an array | `T *p = malloc(n * sizeof *p); if (!p) { /* handle */ }` |
| Zeroed array (overflow-checked) | `T *p = calloc(n, sizeof *p);` |
| Grow | `T *t = realloc(p, new_n * sizeof *t); if (t) p = t; else { /* p still valid */ }` |
| Copy a string | `char *d = malloc(strlen(s) + 1); if (d) memcpy(d, s, strlen(s) + 1);` |
| Output parameter | `void f(int *out) { *out = 42; }` call `f(&x)` |
| Read-only parameter | `void print(const struct Item *it)` |
| Pointer to pointer | `void make(int **pp) { *pp = malloc(sizeof **pp); }` |
| Find leaks and misuse | `gcc -g -fsanitize=address,undefined ...` |

## 4. Data Structures Summary

| Structure | Insert | Search | Delete | Notes |
|---|---|---|---|---|
| Array | O(n) middle, O(1) end (amortized) | O(n) / O(log n) sorted | O(n) | contiguous, cache friendly |
| Singly linked list | O(1) at head | O(n) | O(n) (O(1) with node pointer) | no random access |
| Doubly linked list | O(1) with node | O(n) | O(1) with node | extra pointer, easy reverse traversal |
| Stack / queue (array or list) | O(1) | n/a | O(1) | LIFO / FIFO; circular buffer for queues |
| Binary heap | O(log n) | O(n) | O(log n) top | priority queue |
| Binary search tree | O(h) | O(h) | O(h) | h = log n if balanced, n worst case |
| Hash table (chaining) | O(1) avg | O(1) avg | O(1) avg | O(n) worst case |
| Graph (adjacency list) | O(1) edge | O(V+E) BFS/DFS | | sparse graphs |

## 5. File Handling Reference

| Task | Function(s) | Notes |
|---|---|---|
| Open / close | `fopen(path, mode)` / `fclose(fp)` | always check for `NULL`; check `fclose` too |
| Modes | `r w a r+ w+ a+` (+`b` for binary) | `w` truncates! |
| Text formatted | `fprintf`, `fscanf` | check `fscanf`'s return value |
| Text line / char | `fgets`, `fputs`, `fgetc`, `fputc` | read loops: test the return value, not `feof` |
| Binary blocks | `fread`, `fwrite` | returns **items** transferred; not portable for structs |
| Random access | `fseek`, `ftell`, `rewind` | `SEEK_SET/CUR/END` |
| Errors | `perror`, `strerror(errno)`, `ferror`, `feof` | `feof` is true only after a failed read |
| Manage | `remove`, `rename`, `tmpfile` | use temp file + rename for safe saves |

## 6. Complexity Analysis Introduction

**Big O** describes how the cost of an algorithm grows with input size `n`, ignoring constants: `O(1) < O(log n) < O(n) < O(n log n) < O(n^2) < O(2^n)`. Count the dominant operation: a loop over `n` is O(n); a loop inside a loop over `n` is O(n^2); halving the problem each step is O(log n). Always state the *case* (best, average, worst) and the *resource* (time or space). Example from this level: finding a value in an unsorted array is O(n), in a sorted array with binary search O(log n), and in a hash table O(1) on average. Complexity predicts scaling, not speed for small `n`: measure (Module 28) before optimizing.

## 7. Intermediate Projects

| Project | What it practices | Platform |
|---|---|---|
| [Student Management System](Projects/Student%20Management%20System/README.md) | Add, list (sorted by marks), update and delete students; data is loaded from and saved to a text file so it survives between runs | Portable |
| [Library Management System](Projects/Library%20Management%20System/README.md) | A small library catalog: add books, search by title/author (case-insensitive), issue to a member, return, and persist everything to a file | Portable |
| [Contact Management System](Projects/Contact%20Management%20System/README.md) | An address book with validated phone numbers and e-mail addresses, sorted listing, search, edit and delete | Portable |
| [Inventory Management System](Projects/Inventory%20Management%20System/README.md) | Track stock for items identified by SKU: receive and sell stock, flag low stock and compute total inventory value | Portable |
| [Banking System Using Structures](Projects/Banking%20System%20Using%20Structures/README.md) | An in-memory bank: open accounts with a 4-digit PIN, deposit, withdraw, transfer, apply interest and print a statement of the last 6 transactions per account | Portable |
| [Linked List Implementation](Projects/Linked%20List%20Implementation/README.md) | A reusable singly linked list library (`list.h`/`list.c`) with head and tail pointers and a driver (`main.c`) that checks every operation | Portable |
| [Stack and Queue Implementation](Projects/Stack%20and%20Queue%20Implementation/README.md) | Two small libraries: a growable array-based `Stack` and a circular-buffer `Queue`, plus two classic applications (postfix expression evaluation and a round-robin scheduler) | Portable |
| [File-Based Employee Database](Projects/File-Based%20Employee%20Database/README.md) | Employees are stored as fixed-size binary records, which allows random access: update a salary or mark a record deleted without rewriting the file | Portable |

## 8. Completion Checklist

- [ ] Module 11: Advanced Functions (README read, program run under ASan, exercises done)
- [ ] Module 12: Pointers (README read, program run under ASan, exercises done)
- [ ] Module 13: Memory Management (README read, program run under ASan, exercises done)
- [ ] Module 14: Structures (README read, program run under ASan, exercises done)
- [ ] Module 15: Unions and Enumerations (README read, program run under ASan, exercises done)
- [ ] Module 16: Storage Classes and Scope (README read, program run under ASan, exercises done)
- [ ] Module 17: Preprocessor Directives (README read, program run under ASan, exercises done)
- [ ] Module 18: File Handling (README read, program run under ASan, exercises done)
- [ ] Module 19: Bitwise Programming (README read, program run under ASan, exercises done)
- [ ] Module 20: Data Structures Using C (README read, program run under ASan, exercises done)
- [ ] All 8 intermediate projects built, run and understood
- [ ] I can draw the memory layout (stack, heap, pointers) of a linked list on paper
- [ ] I can find a leak and a use-after-free with AddressSanitizer
- [ ] I can implement a stack, a queue and a linked list from memory

## 9. Readiness Criteria for the Advanced Level

You are ready for Module 21 when you can, **from a blank file**:

1. implement a singly linked list with insert, delete, reverse and free, with zero ASan errors;
2. write a function that takes `int **` and explains who owns the memory;
3. read a binary file of fixed-size records and update record *k* in place;
4. explain structure padding and why `fwrite(&struct, ...)` is not a portable file format;
5. implement a hash table with chaining and a binary search tree, and state their complexities;
6. split a program into `.h`/`.c` files with include guards and compile it with one `gcc` command;
7. state the difference between a pointer and an array, and between `const int *p` and `int *const p`.

---

Back to the [course home](../README.md) | Previous: [Beginner](../Beginner/README.md) | Next: [Advanced](../Advanced/README.md)
