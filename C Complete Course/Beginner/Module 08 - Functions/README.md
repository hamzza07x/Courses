# Module 08: Functions

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Functions split a program into named, reusable pieces. They make code shorter, testable and understandable. C passes every argument **by value**, which is the central idea of this module.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare (prototype), define and call functions.
- Explain parameters vs arguments and return types.
- Use `return` correctly, including from `void` functions.
- Explain call by value and its consequences.
- Distinguish local, global and block scope.
- Write correct recursive functions with base cases.

## 3. Prerequisites

Modules 03-07.

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to functions

A **function** is a named block of code with optional inputs (parameters) and an optional output (return value). `main` is itself a function. Standard library functions (`printf`, `strlen`) are used the same way as your own.

### 4.2. Advantages of functions

Reuse (write once, call many times), readability (names describe intent), easier testing and debugging, divide-and-conquer design, smaller scopes (fewer variable clashes), and team work on separate pieces.

### 4.3. Function declaration

A **declaration** (prototype) tells the compiler the name, return type and parameter types before the function is used: `int add(int a, int b);`. Without a prototype modern compilers reject the call (implicit declarations were removed in C99). Put prototypes in headers.

### 4.4. Function definition

The **definition** provides the body: `int add(int a, int b) { return a + b; }`. It must match the declaration. A function is defined once but can be declared many times.

### 4.5. Function calling

`result = add(3, 4);` evaluates the arguments, copies them into the parameters, runs the body and replaces the call by the returned value. The order in which arguments are evaluated is unspecified.

### 4.6. Function parameters and arguments

*Parameters* are the variables in the definition; *arguments* are the values supplied by the caller. They are matched by position and converted to the parameter types. `f(void)` means no parameters.

### 4.7. Return types and the return statement

The return type states what the function gives back (`int`, `double`, `void`, a pointer, a struct). `return expr;` ends the function immediately and gives `expr` (converted to the return type) to the caller. A non-`void` function must return a value on every path; falling off the end and using the result is undefined. A `void` function may use `return;`.

### 4.8. Call by value

The parameter receives a **copy** of the argument, so changing the parameter does not change the caller's variable (see `try_to_change`). To modify the caller's object you pass its address (pointers: Modules 11-12).

### 4.9. Scope of variables

Scope is where a name is visible: **block scope** (inside `{ }`), **function scope** (labels), **file scope** (outside any function). An inner declaration may *shadow* an outer one; avoid shadowing.

### 4.10. Local and global variables

*Local* variables live in the function (automatic storage; uninitialized unless you initialize them; destroyed on return). *Global* variables live for the whole program (static storage; zero-initialized) but create hidden coupling: prefer parameters and return values.

### 4.11. Recursion

A function that calls itself. It needs a **base case** (stops) and a **recursive case** that moves toward it. Each call uses stack space; very deep recursion overflows the stack. `factorial` is clean recursion; naive `fibonacci` is exponentially slow, a reminder that recursive is not automatically efficient.

## 5. Syntax and Rules

```c
return_type name(parameter_list);                 /* declaration */
return_type name(parameter_list) { body }          /* definition */
int r = name(arg1, arg2);                          /* call */
void   f(void);   int g(void);   double h(int, int);
```

## 6. Practical Examples

```c
long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
```

## 7. Source Code Explanation

The file [`functions.c`](functions.c) is the runnable companion to this README.

Prototypes come first, then `main` uses the functions defined below. Sections show: calling and returning, call by value (`try_to_change`), functions used as conditions (`is_prime`), block-scope shadowing, a global ticket counter, and three recursion examples (`factorial`, `fibonacci`, `countdown`). The two ticket calls are separate statements because the evaluation order of function arguments is unspecified.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic functions.c -o functions
./functions
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g functions.c -o functions
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined functions.c -o functions_san
./functions_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `functions.exe`; run it as `./functions.exe` (or `functions.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
---- Calling and returning ----
add(3, 4) = 7
average(17, 4) = 4.25
---- Call by value ----
  inside try_to_change: x = 50
  after the call, n is still 5
---- Return values in conditions ----
11 13 17 19 <- primes between 10 and 20
---- Scope ----
outer x = 1
inner x = 2
outer x again = 1
global_counter before=100
tickets issued: 101, 102 (global_counter now 102)
---- Recursion ----
5! = 120, 10! = 3628800
fibonacci(0..9): 0 1 1 2 3 5 8 13 21 34 
countdown: 5 4 3 2 1 liftoff!
```

## 10. Common Mistakes

**1. Expecting a function to change the caller's variable**  
Arguments are copies. Use pointers when you need to modify the original.

**2. Missing return on some path**  
Undefined behavior if the caller uses the value. -Wall warns.

**3. No base case in recursion**  
Stack overflow.

**4. Prototype mismatch**  
Declaration and definition types differ: link errors or UB.

**5. Overusing globals**  
Hidden dependencies make bugs hard to find.

## 11. Best Practices

- Give every function one clear job and a verb name.
- Declare prototypes in headers.
- Prefer parameters/returns to globals.
- Use `const` on pointer parameters you don't modify.
- Keep functions short (a screenful).
- Make recursion obviously terminate.

## 12. Practice Exercises

### Beginner (5)

1. Write `square(int)` and call it for 1..5.
   *Hint: Return `x*x`.*
2. Write `max3(a,b,c)`.
   *Hint: Use two comparisons.*
3. Write `is_even(n)` returning 1 or 0.
   *Hint: `n % 2 == 0`.*
4. Write `print_line(char c, int n)` that prints a line of characters.
   *Hint: void.*
5. Write a function that returns the sum of 1..n.
   *Hint: Loop.*

### Intermediate (3)

6. Write `gcd(a,b)` recursively and iteratively.
   *Hint: Euclid.*
7. Show with a program that swapping two ints via a function fails, and explain why.
   *Hint: Copies.*
8. Write `power(base, exp)` recursively; handle exp = 0 and negative exponent.
   *Hint: exp/2 speedup.*

### Challenging (2)

9. Write the recursive Tower of Hanoi and count moves for n = 10 (should be 1023).
   *Hint: Move n-1, move disk, move n-1.*
10. Compute fibonacci(40) with memoization using a static array and compare time with naive recursion.
   *Hint: `static long memo[41]`.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Is C pass-by-value or pass-by-reference?
2. Declaration vs definition?
3. What is a prototype?
4. What happens if a non-void function reaches the end without return?
5. What is recursion's cost?
6. Difference between parameter and argument?
7. Where do local variables live?
8. Are local variables initialized?
9. What does `void f(void)` mean?
10. Why avoid globals?

### Answers

1. Always pass-by-value; references are simulated with pointers.
2. Declaration states the interface; definition provides the body (and storage for objects).
3. A declaration including parameter types.
4. Undefined behavior if the value is used (except main, which implicitly returns 0).
5. Stack frames; depth limited.
6. Parameter is the variable in the definition; argument is the value passed.
7. Stack (automatic storage), typically.
8. No, only if you initialize them.
9. No parameters and no return value.
10. Hidden coupling, hard testing, not thread-safe.

## 14. Quick Revision

- Prototype, definition, call.
- Arguments are copied: call by value.
- Every non-void path must return.
- Locals are uninitialized; globals are zero-initialized.
- Recursion needs a base case.
- Avoid shadowing and globals.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
