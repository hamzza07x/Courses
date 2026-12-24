# Module 07: Loops and Iteration

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Loops repeat work. Choosing the right loop and controlling it precisely (start, condition, update) is the difference between a correct program and an infinite loop or an off-by-one error.

## 2. Learning Objectives

By the end of this module you will be able to:

- Write `for`, `while` and `do-while` loops and choose among them.
- Nest loops to process tables and patterns.
- Use `break` and `continue` precisely.
- Create intentional infinite loops safely.
- Avoid off-by-one, empty-body and floating-point counter mistakes.

## 3. Prerequisites

Modules 05-06 (operators, conditions).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to loops

A **loop** repeats a block while a condition holds. Each pass is an *iteration*. A loop has an initialization, a continuation condition and an update; if any of these is wrong the loop never ends or runs the wrong number of times.

### 4.2. for loop

`for (init; condition; update) body`. Best when the number of iterations is known. C99 allows declaring the counter inside: `for (int i = 0; i < n; i++)` (scope limited to the loop). Any part can be empty; several variables are allowed with the comma operator.

### 4.3. while loop

`while (cond) body` tests **before** each iteration and may run zero times. Best when the number of iterations depends on data (reading until EOF, digit extraction).

### 4.4. do-while loop

`do { body } while (cond);` tests **after** the body, so it always runs at least once. Ideal for menus and input validation. Note the final `;`.

### 4.5. Nested loops

A loop inside a loop: total iterations = outer x inner. Used for tables, patterns, matrices and pairwise comparisons. Watch the cost: two nested loops over n items is O(n^2).

### 4.6. Infinite loops

`for (;;)` or `while (1)` loop forever until `break`, `return` or `exit`. They are legitimate for servers and event loops, and a bug when unintentional.

### 4.7. break statement

Exits the nearest enclosing loop or switch immediately. To leave nested loops use a flag, `return` from a function, or (carefully) `goto`.

### 4.8. continue statement

Skips the rest of the current iteration. In a `for` loop the update expression still runs; in `while`/`do-while` jump to the condition, so make sure the update happens before `continue`.

### 4.9. Loop control variables

The variable(s) that decide when the loop ends. Prefer integer counters (`size_t` for indexes), keep the update in one place, do not modify the counter in the body unless necessary, and never use a floating-point counter as the loop condition.

### 4.10. Common loop mistakes

Off-by-one (`<=` vs `<`), stray `;` after the header, `=` instead of `==`, missing update, `unsigned i >= 0` always true, modifying the array while looping, float equality conditions.

## 5. Syntax and Rules

```c
for (int i = 0; i < n; i++) { ... }
while (cond) { ... }
do { ... } while (cond);
for (;;) { if (done) break; }
```

## 6. Practical Examples

```c
int sum = 0;
for (int i = 1; i <= 100; i++) sum += i;      /* 5050 */
```

## 7. Source Code Explanation

The file [`loops_and_iteration.c`](loops_and_iteration.c) is the runnable companion to this README.

`demo_for` (count up, count down by 2, two control variables), `demo_while` (digit sum), `demo_do_while` (at-least-once division), `demo_nested` (triangle and multiplication grid), `demo_break_continue_infinite` (an intentional `for(;;)` with `continue`/`break`), `demo_search_nested_break` (leaving two loops with a flag condition) and `demo_mistakes` (explanations of the usual traps).

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic loops_and_iteration.c -o loops_and_iteration
./loops_and_iteration
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g loops_and_iteration.c -o loops_and_iteration
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined loops_and_iteration.c -o loops_and_iteration_san
./loops_and_iteration_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `loops_and_iteration.exe`; run it as `./loops_and_iteration.exe` (or `loops_and_iteration.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
for: 1 2 3 4 5 
for (counting down by 2): 10 8 6 4 2 
for (several control variables): (0,5) (1,4) (2,3) 
while: 12345 has 5 digits, digit sum 15
do-while: divided by 3 until <=1 took 4 steps (value=1)
nested loops (triangle):
* 
* * 
* * * 
* * * * 
multiplication grid 3x4:
  1  2  3  4
  2  4  6  8
  3  6  9 12
infinite loop + continue + break: first odd n with n*n>200 is 15
continue demo (skip multiples of 3 up to 10): 1 2 4 5 7 8 10 
nested search: 6 found at row 1 col 2
common mistakes (safe versions shown):
  off-by-one: i<5 runs 5 times; i<=5 would run 6.
  float counters drift: after 10 additions of 0.1 the loop count was controlled by an int (10), not by x==1.0
  semicolon after for(...) makes an EMPTY body; unsigned i>=0 is always true.
```

## 10. Common Mistakes

**1. Off-by-one**  
Array of 5: valid indexes 0..4. Use `i < 5`.

**2. Stray semicolon**  
`for (...);` has an empty body.

**3. Unsigned countdown**  
`for (unsigned i = 5; i >= 0; i--)` never ends. Use `for (size_t i = n; i-- > 0;)`.

**4. Float loop condition**  
`x != 1.0` after adding 0.1 ten times may never be false.

**5. `continue` skipping the update in while**  
The loop never ends if the increment is after `continue`.

## 11. Best Practices

- Use `for` for counted loops, `while` for data-driven, `do-while` for at-least-once.
- Declare counters in the loop header.
- Test boundary cases: zero, one, many.
- Keep loop bodies short; extract functions.
- Use `size_t` for array indexes.

## 12. Practice Exercises

### Beginner (5)

1. Print 1 to 20.
   *Hint: for.*
2. Sum of digits of an integer.
   *Hint: `%10`, `/10`.*
3. Multiplication table of N.
   *Hint: for.*
4. Print a right triangle of stars.
   *Hint: Nested loops.*
5. Count the characters in a string without strlen.
   *Hint: Loop to '\0'.*

### Intermediate (3)

6. Print the first N Fibonacci numbers iteratively.
   *Hint: Two variables.*
7. Print all prime numbers up to N using trial division.
   *Hint: Stop at sqrt.*
8. Menu with do-while that repeats until the user chooses Quit.
   *Hint: Validate input.*

### Challenging (2)

9. Implement the Sieve of Eratosthenes for N = 10000 and print the count of primes.
   *Hint: Array of flags.*
10. Print Pascal's triangle with correct alignment for 10 rows.
   *Hint: Binomial coefficient iterative.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Which loop always runs once?
2. Does `continue` run the `for` update?
3. How do you exit two nested loops?
4. What is `for(;;)`?
5. Why is `unsigned i >= 0` always true?
6. Can `for` have multiple variables?
7. What is an off-by-one error?
8. Difference between break and continue?
9. Is `while(1);` legal?
10. How can you avoid float-counter bugs?

### Answers

1. do-while.
2. Yes.
3. Flag, return from a function, or goto.
4. An infinite loop (empty condition = true).
5. Unsigned values are never negative.
6. Yes via the comma operator.
7. Running one iteration too many or too few.
8. break leaves the loop; continue skips to the next iteration.
9. Yes; it spins forever.
10. Use an integer counter and compute the float value from it.

## 14. Quick Revision

- for = counted, while = condition-driven, do-while = at least once.
- break leaves the loop; continue skips the rest of an iteration.
- Off-by-one and unsigned underflow are the classic bugs.
- Use integer loop counters.
- Nested loops multiply cost.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
