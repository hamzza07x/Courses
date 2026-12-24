# Module 11: Advanced Functions

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

You already know functions. This module goes deeper: how parameters really travel, how to give functions the power to change caller data, the main forms of recursion, hiding helpers with `static`, and passing behavior around with function pointers.

## 2. Learning Objectives

By the end of this module you will be able to:

- Write correct prototypes and explain why they exist.
- Explain call by value in depth and simulate call by reference with pointers.
- Write direct, indirect and tail-recursive functions.
- Use `static` functions to hide implementation details.
- Declare, store and call function pointers, including `qsort` callbacks.
- Organize code into modules.

## 3. Prerequisites

Modules 08-10 (functions, arrays, strings) and a first look at `&` and `*`.

## 4. Detailed Conceptual Explanation

### 4.1. Function prototypes

A prototype declares name, return type and parameter types before use. It lets the compiler check argument counts and types and perform conversions. Mutually recursive functions need prototypes because each must be declared before the other's body. Prototypes normally live in headers; with an empty list `f()` the parameters are *unspecified* in C (before C23), so always write `f(void)`.

### 4.2. Function parameter passing and call by value in depth

C evaluates each argument and **copies** it into the parameter. The parameter is a new local object: changing it never changes the caller's variable. This also applies to pointers: the *address* is copied (so `*p = ...` changes the caller's object), but reassigning `p` itself changes only the copy. Arrays are not copied: they decay to a pointer to the first element, and structs are copied entirely.

### 4.3. Simulating call by reference

C has no references. To let a function modify a caller's object, pass its address and dereference it: `void swap(int *a, int *b)`. The pointer is still passed by value, but it carries the location. Use this for output parameters (several results) and for large objects (pass `const T *`). To change a *pointer* in the caller, pass a pointer to the pointer (`int **`).

### 4.4. Recursive functions

Recursion solves a problem by reducing it to smaller instances. Every recursive function needs a base case and progress toward it. Cost: one stack frame per active call.

### 4.5. Direct recursion

The function calls itself: `power_direct` halves the exponent, giving O(log n) depth instead of O(n).

### 4.6. Indirect recursion

Function A calls B and B calls A (`is_even`/`is_odd`). Needs prototypes. Useful for parsers (expression/term/factor).

### 4.7. Tail recursion

A call in tail position is the last thing the function does, with nothing left to do after it returns (`return fact_tail(n-1, acc*n)`). Optimizing compilers (GCC at -O2) can turn it into a loop, but **the C standard does not guarantee tail-call optimization**, so don't rely on it for unbounded depth.

### 4.8. Static functions

A function declared `static` has internal linkage: visible only inside its translation unit (`.c` file). Use it for helpers so names don't collide and the compiler can optimize (inline) them more freely.

### 4.9. Function pointers

A function pointer stores the address of a function: `int (*op)(int,int) = add;` and is called `op(2,3)`. Use `typedef int (*binary_op)(int,int);` for readability. Applications: callbacks (`qsort`, event handlers), dispatch tables, strategy patterns. Do not cast between incompatible function pointer types.

### 4.10. Modular programming

Split a program into modules, each with a header (`.h`: the public interface, prototypes and types) and a source file (`.c`: implementation, with private helpers `static`). Benefits: encapsulation, separate compilation, reuse and teamwork. Module 22 and 29 show multi-file builds.

## 5. Syntax and Rules

```c
void swap(int *a, int *b);                    /* output via pointers */
void reset(int **pp);                         /* modify the caller's pointer */
typedef int (*binary_op)(int, int);           /* function pointer type */
binary_op f = add;   int r = f(2, 3);
static int helper(int x);                     /* internal linkage */
qsort(arr, n, sizeof arr[0], compare);        /* callback */
```

## 6. Practical Examples

```c
static int compare_ints(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);        /* never x - y: it can overflow */
}
```

## 7. Source Code Explanation

The file [`advanced_functions.c`](advanced_functions.c) is the runnable companion to this README.

The first block shows `swap_wrong` (copies) vs `swap_right` (pointers), multiple outputs through pointers, and the pointer-to-pointer subtlety. Then `power_direct`, `is_even`/`is_odd` and `fact_tail`. Then the `static` helper `clamp`, a function-pointer table, and `qsort` with a callback.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic advanced_functions.c -o advanced_functions
./advanced_functions
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g advanced_functions.c -o advanced_functions
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined advanced_functions.c -o advanced_functions_san
./advanced_functions_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `advanced_functions.exe`; run it as `./advanced_functions.exe` (or `advanced_functions.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== call by value vs pointers ===
after swap_wrong: x=1 y=2 (unchanged)
after swap_right: x=2 y=1
stats: min=1 max=9 avg=5.25 (3 results through pointer parameters)
after reassign_pointer_wrong: *p=5
after reassign_pointer_right: *p=999

=== recursion ===
power_direct(2,30)=1073741824, is_even(10)=1 is_odd(7)=1 (indirect)
fact_tail(10,1)=3628800 (tail recursive)

=== static function and function pointers ===
clamp(150,0,100)=100 clamp(-5,0,100)=0
apply(add, 6, 7) = 13
apply(mul, 6, 7) = 42
qsort with callback: 1 2 5 7 9 

Modular programming: see how this file groups related functions; in real projects each group becomes a .c/.h pair (Module 22/29).
```

## 10. Common Mistakes

**1. Believing arguments are references**  
A swap function without pointers does nothing to the caller's variables.

**2. Returning a pointer to a local variable**  
The local dies on return: dangling pointer.

**3. Missing base case or no progress toward it**  
Infinite recursion and stack overflow.

**4. Subtracting in comparators**  
`return x - y;` can overflow. Use `(x > y) - (x < y)`.

**5. Mismatched function pointer types**  
Calling through an incompatible pointer type is undefined.

## 11. Best Practices

- Use `const` for read-only pointer parameters.
- Prefer return values to output parameters when there is one result.
- Mark file-private helpers `static`.
- Document ownership and lifetime of pointer parameters.
- Avoid unbounded recursion; convert to loops when depth is large.
- Use `typedef` for function-pointer types.

## 12. Practice Exercises

### Beginner (5)

1. Write `swap` with pointers and prove it works.
   *Hint: Use temporary variable.*
2. Write `min_max(int*, size_t, int*, int*)`.
   *Hint: Output parameters.*
3. Recursively sum digits.
   *Hint: `n%10 + f(n/10)`.*
4. Write a function `apply_twice(f, x)`.
   *Hint: Pass a function pointer.*
5. Mark a helper `static` and explain who can call it.
   *Hint: Another .c file.*

### Intermediate (3)

6. Write a tail-recursive `gcd` and inspect GCC -O2 assembly for a loop.
   *Hint: `gcc -O2 -S`.*
7. Implement a calculator using an array of function pointers indexed by operator.
   *Hint: Table lookup.*
8. Sort an array of strings with `qsort` and a callback.
   *Hint: Comparator receives `char **`.*

### Challenging (2)

9. Implement mutual recursion for a tiny expression parser handling + and * with parentheses.
   *Hint: expr -> term -> factor.*
10. Write `map`, `filter` and `reduce` for int arrays using function pointers.
   *Hint: Callback signatures.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Why can't `swap(int a,int b)` swap the caller's variables?
2. How do you simulate call by reference?
3. How do you change a caller's pointer?
4. What is tail recursion and does C guarantee optimization?
5. What does `static` mean on a function?
6. Why does mutual recursion need a prototype?
7. Syntax of a pointer to `int f(int,int)`?
8. Why is `x - y` a bad comparator?
9. Can a function return an array?
10. Why does `f()` differ from `f(void)` before C23?

### Answers

1. Parameters are copies.
2. Pass an address and dereference it.
3. Pass a pointer to the pointer.
4. Recursive call is the last action; no guarantee in C.
5. Internal linkage: private to the file.
6. Name must be declared before use.
7. `int (*p)(int,int)`.
8. Overflow.
9. Not by value; return a pointer, or wrap it in a struct.
10. Empty parentheses leave parameters unspecified.

## 14. Quick Revision

- Everything is passed by value; pointers carry addresses.
- Pointer-to-pointer to change a pointer.
- Recursion needs a base case; tail calls may be optimized, not guaranteed.
- `static` functions are file-private.
- Function pointers enable callbacks and tables.
- Modules = header + source.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
