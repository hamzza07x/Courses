# Module 06: Conditional Statements

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Programs must make decisions. Conditional statements select which code runs based on a condition. In C, any non-zero scalar value is true and zero is false, which is flexible but a source of classic bugs.

## 2. Learning Objectives

By the end of this module you will be able to:

- Write `if`, `if-else`, nested `if-else` and `else-if` ladders.
- Use `switch` with `break` and `default` correctly.
- Recognize intentional fall-through and nested switch behavior.
- Use conditional expressions where they improve clarity.
- Avoid dangling-else and `=` vs `==` bugs.

## 3. Prerequisites

Modules 03-05 (types, I/O, relational and logical operators).

## 4. Detailed Conceptual Explanation

### 4.1. if statement

`if (condition) statement;` runs the statement only when the condition is non-zero. Always use braces `{ }`, even for one statement, to prevent mistakes when adding lines later.

### 4.2. if-else statement

`if (c) A else B` runs exactly one branch. Use it for two-way decisions such as even/odd.

### 4.3. Nested if-else

An `if` inside another `if`. An `else` always binds to the nearest unmatched `if` (the *dangling else*), so braces are the safest way to express intent. Deep nesting hurts readability: prefer early returns or combine conditions with `&&`.

### 4.4. else-if ladder

A chain `if ... else if ... else ...` tests conditions in order and runs the first true branch only. Put the most specific or most likely conditions first and finish with a final `else` for unexpected values.

### 4.5. switch statement

`switch (integer_expr) { case CONST: ... }` jumps to the matching `case` label. The controlling expression must have integer type (not `double`, not strings); case labels must be distinct integer constant expressions. It is clearer than a long ladder for discrete values.

### 4.6. break and default

Without `break`, execution **falls through** into the next case. Fall-through is useful only when deliberate (grouping labels like `case 'a': case 'e':`) and should be commented (C23/GCC: `[[fallthrough]];` / `__attribute__((fallthrough))`). `default:` handles every unmatched value: include it.

### 4.7. Nested switch

A `switch` inside a `case` of another; an inner `break` only leaves the inner switch.

### 4.8. Conditional expressions

`cond ? a : b` selects a value; chains like `x>0 ? 1 : x<0 ? -1 : 0` are legal but unreadable beyond one level. Both branches must be type-compatible.

## 5. Syntax and Rules

```c
if (cond) { ... } else if (cond2) { ... } else { ... }
switch (expr) {
case 1: ...; break;
case 2: case 3: ...; break;   /* grouped labels */
default: ...;
}
value = (cond) ? a : b;
```

## 6. Practical Examples

```c
if (score >= 50) puts("pass"); else puts("fail");
switch (op) { case '+': r = a + b; break; default: puts("bad op"); }
```

## 7. Source Code Explanation

The file [`conditional_statements.c`](conditional_statements.c) is the runnable companion to this README.

Each helper shows one construct. `grade_for` is a ladder with range validation. `demo_switch_calc` is a calculator with a `default` branch and a zero-division guard. `demo_switch_fallthrough` groups vowel labels intentionally. `demo_nested_switch` shows that an inner break only exits the inner switch. `demo_conditional_expr` shows nested ternaries (one level).

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic conditional_statements.c -o conditional_statements
./conditional_statements
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g conditional_statements.c -o conditional_statements
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined conditional_statements.c -o conditional_statements_san
./conditional_statements_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `conditional_statements.exe`; run it as `./conditional_statements.exe` (or `conditional_statements.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== if ===
temperature=35: hot
temperature=20: not hot

=== if-else ===
7 is odd, 10 is even

=== nested if-else ===
admitted | admitted with guardian | denied

=== else-if ladder ===
95->A 85->B 72->C 61->D 10->F 120->?

=== switch ===
8.00 + 2.00 = 10.00
division by zero rejected
unknown operator '%'

=== switch fall-through ===
'e' is a vowel
'k' is a consonant
'7' is not a letter

=== nested switch ===
Engineering, senior
Engineering, unknown level
Unknown department

=== conditional expression ===
max(4,9)=9, sign of a: positive
max(-3,-8)=-3, sign of a: negative
```

## 10. Common Mistakes

**1. Missing `break`**  
Unintended fall-through executes the next case. Compile with `-Wimplicit-fallthrough` (part of -Wextra).

**2. `if (x = 0)`**  
Assignment in the condition. Write `==`.

**3. Semicolon after `if (...)`**  
`if (x > 3);` makes an empty body, and the next line always runs.

**4. Dangling else**  
Without braces the else attaches to the nearest if.

**5. Switch on a string or float**  
Not allowed. Use `strcmp` in an if-chain, or convert to an integer.

## 11. Best Practices

- Always use braces.
- Include `default` in every switch.
- Comment deliberate fall-through.
- Order ladder conditions from most specific to most general.
- Prefer early returns to deep nesting.

## 12. Practice Exercises

### Beginner (5)

1. Print whether a number is positive, negative, or zero.
   *Hint: Ladder.*
2. Check if a year is a leap year.
   *Hint: `%4`, `%100`, `%400`.*
3. Assign grades from marks with an else-if ladder.
   *Hint: Validate 0-100.*
4. Print the weekday name from 1-7 using switch.
   *Hint: Add default.*
5. Find the largest of three numbers.
   *Hint: Use `&&`.*

### Intermediate (3)

6. Write a calculator with switch that rejects division by zero.
   *Hint: Return code from a function.*
7. Convert a month number to days in that month (leap-year aware).
   *Hint: Group labels.*
8. Write a function classifying a triangle (equilateral/isosceles/scalene/invalid).
   *Hint: Triangle inequality.*

### Challenging (2)

9. Implement `int compare_dates(y1,m1,d1,y2,m2,d2)` returning -1/0/1 without nesting more than two levels.
   *Hint: Chain comparisons.*
10. Rewrite a 10-branch else-if ladder as a lookup table plus one `if`.
   *Hint: Array of thresholds.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is considered true in C?
2. What does `else` bind to?
3. Can switch use strings?
4. What happens without `break`?
5. Is `default` mandatory?
6. Can two case labels have the same value?
7. What is the type of `a > b`?
8. switch vs else-if?
9. Can a case label be a variable?
10. Why braces on single-statement if?

### Answers

1. Any non-zero value.
2. The nearest unmatched `if`.
3. No, only integer types.
4. Fall-through to the next case.
5. No, but strongly recommended.
6. No, compile error.
7. `int` (0 or 1).
8. switch for discrete integer constants (may compile to a jump table); else-if for ranges and complex conditions.
9. No, it must be a constant expression.
10. Prevents bugs when statements are added later.

## 14. Quick Revision

- Non-zero is true.
- Braces always; `==` not `=`.
- Ladder runs the first true branch only.
- switch: integer type, `break`, `default`.
- Fall-through must be intentional and commented.
- Ternary for simple value selection only.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
