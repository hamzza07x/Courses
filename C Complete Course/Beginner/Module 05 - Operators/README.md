# Module 05: Operators

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Operators combine values into expressions. Knowing exactly how each operator behaves, including precedence, associativity and the few that cause undefined behavior, is essential for writing correct conditions and calculations.

## 2. Learning Objectives

By the end of this module you will be able to:

- Use arithmetic, relational, logical and assignment operators correctly.
- Differentiate prefix and postfix increment/decrement.
- Apply the conditional (`?:`) operator and `sizeof`.
- Perform simple bitwise operations.
- Predict evaluation order using precedence and associativity rules.

## 3. Prerequisites

Modules 02-04 (variables, types, printf).

## 4. Detailed Conceptual Explanation

### 4.1. Arithmetic operators

`+ - * / %` (and unary `+ -`). Integer `/` truncates toward zero (C99+); `%` yields the remainder with the sign of the dividend (`-17 % 5 == -2`). Division or modulo by zero is undefined for integers.

### 4.2. Relational operators

`< > <= >= == !=` yield `int` 1 (true) or 0 (false). Note `a < b < c` does not mean 'b is between a and c'.

### 4.3. Logical operators

`&&`, `||`, `!` treat 0 as false and non-zero as true. `&&` and `||` **short-circuit**: the right side is skipped when the left decides the result, and there is a sequence point after the left operand.

### 4.4. Assignment operators

`=` and compound forms `+= -= *= /= %= &= |= ^= <<= >>=`. Assignment is an expression whose value is the assigned value, and it is right-associative (`a = b = c = 9`).

### 4.5. Increment and decrement

`++i`/`--i` (prefix: change then use) and `i++`/`i--` (postfix: use then change). Modifying the same variable twice without a sequence point (`i = i++ + ++i`) is undefined behavior.

### 4.6. Bitwise operators (introduction)

`& | ^ ~ << >>` work on individual bits of integers; covered in depth in Module 19. Use unsigned operands to avoid implementation-defined or undefined results (e.g. right-shifting negatives, shifting into the sign bit).

### 4.7. Conditional operator

`cond ? a : b` evaluates `cond`, then only one of `a`/`b`. It is the only ternary operator and is an expression, so it can appear inside `printf` arguments or initializers.

### 4.8. sizeof operator

`sizeof` yields the size in bytes of a type or expression. It is an operator, not a function; its operand is not evaluated (except for VLAs). `sizeof arr / sizeof arr[0]` gives an array's element count, but only for true arrays, not for pointers.

### 4.9. Operator precedence

Highest to lowest (simplified): postfix `() [] . -> ++ --`; unary `! ~ ++ -- + - * & sizeof (cast)`; `* / %`; `+ -`; `<< >>`; `< <= > >=`; `== !=`; `&`; `^`; `|`; `&&`; `||`; `?:`; assignments; `,`. Notice `&`, `^`, `|` rank *below* `==`, so `x & 1 == 0` means `x & (1 == 0)`.

### 4.10. Operator associativity

When operators have equal precedence, associativity decides grouping: most binary operators are left-to-right (`100-30-20`), while assignment, the conditional operator and unary operators are right-to-left. Precedence and associativity do **not** specify evaluation order of operands (`f() + g()` may call either first).

## 5. Syntax and Rules

```c
result = a + b * c;                 /* precedence */
flag = (x > 0) && (y > 0);          /* logical */
max  = (a > b) ? a : b;             /* conditional */
count++; --count;  total += n;      /* inc/dec, compound */
mask = (1u << 3) | (1u << 0);       /* bitwise */
```

## 6. Practical Examples

```c
int is_even = (n % 2 == 0);
int in_range = (x >= 1) && (x <= 10);   /* never 1 <= x <= 10 */
```

## 7. Source Code Explanation

The file [`operators.c`](operators.c) is the runnable companion to this README.

Six demos: arithmetic incl. negative division; relational/logical with a short-circuit proof; every compound assignment plus prefix/postfix; bitwise basics; the conditional operator and `sizeof`; precedence/associativity examples. Two deliberately unparenthesized expressions are wrapped in a GCC-specific `#pragma GCC diagnostic` so they compile warning-free while still showing the rule.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic operators.c -o operators
./operators
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g operators.c -o operators
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined operators.c -o operators_san
./operators_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `operators.exe`; run it as `./operators.exe` (or `operators.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== Demo 1: arithmetic ===
17 + 5 = 22 | - = 12 | * = 85 | / = 3 | % = 2
-17 / 5 = -3, -17 % 5 = -2 (C99+: division truncates toward zero)
17 / 5.0 = 3.40

=== Demo 2: relational and logical ===
x<y:1 x>y:0 x==y:0 x!=y:1 x<=7:1 x>=8:0
(x>5 && y>5)=1 (x>8 || y>8)=1 !(x>5)=0
Short-circuit: calls = 0 (right side skipped)

=== Demo 3: assignment and increment/decrement ===
n += 5  -> 15
n -= 3  -> 12
n *= 2  -> 24
n /= 4  -> 6
n %= 4  -> 2
post=5 pre=7 i=7

=== Demo 4: bitwise (introduction) ===
12 & 10 = 8 | 12 | 10 = 14 | 12 ^ 10 = 6 | ~12 (low byte) = 243
1 << 4 = 16 | 256 >> 2 = 64

=== Demo 5: conditional operator and sizeof ===
marks=55 -> Pass
max(3,9) = 9
sizeof(int)=4 sizeof a=4 (sizeof is an operator, not a function)
sizeof arr / sizeof arr[0] = 10 elements

=== Demo 6: precedence and associativity ===
2 + 3 * 4     = 14  (* binds tighter than +)
(2 + 3) * 4   = 20  (parentheses override)
100 - 30 - 20 = 50  (left-to-right: (100-30)-20)
a=b=c=9 -> 9 9 9
1 + 2 << 3    = 24  (+ binds tighter than <<: (1+2)<<3)
5 > 3 > 1     = 0  (relational is left-assoc: (5>3)>1 is 1>1)
Advice: add parentheses whenever precedence is not obvious.
```

## 10. Common Mistakes

**1. `=` instead of `==`**  
`if (x = 5)` assigns and is always true. Enable -Wall.

**2. Chained comparisons**  
`1 < x < 10` is always true. Write `1 < x && x < 10`.

**3. Modifying a variable twice in one expression**  
`i = i++ + ++i` is undefined.

**4. Integer division by zero**  
Crashes (SIGFPE) or is UB. Check the divisor.

**5. Bitwise vs logical**  
`&` is not `&&`; `a & b` does not short-circuit.

## 11. Best Practices

- Parenthesize when precedence isn't obvious.
- One side effect per statement.
- Write ranges as two comparisons.
- Use unsigned types for bit manipulation.
- Keep ternaries short and unnested.

## 12. Practice Exercises

### Beginner (5)

1. Compute and print quotient and remainder of two integers.
   *Hint: `/` and `%`.*
2. Check if a number is odd or even with `%` and with `&`.
   *Hint: `n & 1`.*
3. Print max of three numbers with `?:`.
   *Hint: Nest carefully.*
4. Show the difference between `i++` and `++i` with printf.
   *Hint: Use two variables.*
5. Compute the area of a circle with `double`.
   *Hint: Use a `const` for pi.*

### Intermediate (3)

6. Evaluate by hand then verify: `3 + 4 * 2 > 10 && 5 % 3 == 2`.
   *Hint: Draw the parse tree.*
7. Swap two ints with XOR and explain the risk if both names alias the same object.
   *Hint: `a ^= b; b ^= a; a ^= b;`*
8. Write `is_leap_year` using one return expression.
   *Hint: Divisible by 4 and not 100, or by 400.*

### Challenging (2)

9. Find three expressions in this module that rely on precedence rules and rewrite them with parentheses; then find one that is undefined and fix it.
   *Hint: Search for `i++`.*
10. Implement `bool add_will_overflow(int a,int b)` without signed overflow.
   *Hint: Compare to INT_MAX - b.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Difference between `=` and `==`?
2. What is short-circuit evaluation?
3. Value of `-7 / 2` in C99+?
4. Value of `-7 % 2`?
5. Postfix vs prefix `++`?
6. What does `sizeof` evaluate?
7. Is `i = i++` defined?
8. Precedence: `&` vs `==`?
9. What type does `a < b` have in C?
10. Which operators are right-associative?

### Answers

1. Assignment vs equality comparison.
2. `&&`/`
3. -3 (truncation toward zero).
4. -1.
5. Postfix yields the old value, prefix the new.
6. Nothing at run time (except VLAs): it uses the operand's type.
7. No, undefined behavior.
8. `==` binds tighter, so parenthesize `(x & m) == 0`.
9. `int` (0 or 1).
10. Assignment, `?:`, and unary/prefix operators.

## 14. Quick Revision

- Integer division truncates toward zero.
- `&&`/`||` short-circuit.
- Never modify a variable twice between sequence points.
- Parenthesize bitwise expressions.
- `?:` is an expression.
- `sizeof` is an operator evaluated at compile time.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
