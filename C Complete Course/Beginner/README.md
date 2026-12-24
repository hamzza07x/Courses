# Beginner Level: Modules 01-10

> From "what is a program?" to arrays, strings, functions and your first complete programs.

## 1. Introduction

The Beginner level assumes **no programming experience**. You learn how a C program is written, compiled and run, the basic data types and operators, how to make decisions and repeat work, how to organize code into functions and how to store collections of data in arrays and strings. Everything is practiced with small programs you compile yourself with GCC, and seven complete projects at the end. Plan for roughly 6-8 weeks at 8-10 hours per week (an estimate; go at your own pace and do not skip the exercises).

## 2. Modules 01-10 Overview

| # | Module | Main topics | Platform |
|---|---|---|---|
| 01 | [Introduction to C Programming](Module%2001%20-%20Introduction%20to%20C%20Programming/README.md) | What programming and C are, history, GCC/MinGW/VS Code setup, first program, compilation pipeline | Portable |
| 02 | [Basic Syntax and Fundamentals](Module%2002%20-%20Basic%20Syntax%20and%20Fundamentals/README.md) | Keywords, identifiers, variables, constants, comments, expressions, escape sequences, tokens | Portable |
| 03 | [Data Types](Module%2003%20-%20Data%20Types/README.md) | int/float/double/char/void, modifiers, `sizeof`, limits, conversions and casts, float representation | Portable |
| 04 | [Input and Output](Module%2004%20-%20Input%20and%20Output/README.md) | `printf`/`scanf`, format specifiers, `getchar`/`putchar`, `fgets`/`puts`, safe input validation | Portable |
| 05 | [Operators](Module%2005%20-%20Operators/README.md) | Arithmetic, relational, logical, assignment, bitwise intro, `?:`, precedence and associativity | Portable |
| 06 | [Conditional Statements](Module%2006%20-%20Conditional%20Statements/README.md) | `if`/`else`, ladders, `switch`, fall-through, conditional expressions | Portable |
| 07 | [Loops and Iteration](Module%2007%20-%20Loops%20and%20Iteration/README.md) | `for`/`while`/`do-while`, nesting, `break`/`continue`, infinite loops, common mistakes | Portable |
| 08 | [Functions](Module%2008%20-%20Functions/README.md) | Declaration vs definition, parameters, return values, call by value, scope, recursion | Portable |
| 09 | [Arrays](Module%2009%20-%20Arrays/README.md) | 1-D and multi-dimensional arrays, min/max, searching, sorting, arrays and functions | Portable |
| 10 | [Strings](Module%2010%20-%20Strings/README.md) | Null-terminated strings, `strlen/strcpy/strcat/strcmp/strchr/strstr`, string arrays, safe handling | Portable |

## 3. Learning Outcomes

After this level you can:

- explain compilation and run a program from the command line with warnings enabled;
- choose appropriate types, write correct expressions and avoid integer-division, overflow and precision mistakes;
- read input safely (`fgets` + `strtol`, checked `scanf`) and format output precisely;
- control flow with `if`, `switch`, `for`, `while`, `do-while`, `break` and `continue`;
- design programs from small, single-purpose functions and understand call by value and scope;
- use arrays, 2-D arrays and strings correctly, including searching and sorting, without going out of bounds;
- build a menu-driven console program with validated input.

## 4. Important Concepts Summary

- **C is compiled:** preprocess -> compile -> assemble -> link. Warnings are bugs: `-std=c17 -Wall -Wextra -Wpedantic`.
- **Types have sizes that depend on the implementation:** use `sizeof`, `<limits.h>`, `<stdint.h>`.
- **Integer division truncates; floating point is approximate;** signed overflow is undefined.
- **Input is hostile:** check return values, bound every string read, never use `gets`.
- **Everything is passed by value;** arrays decay to pointers when passed to functions, so pass the length too.
- **A string is a `char` array ending in `'\0'`;** copy with a known size; compare with `strcmp`.
- **Arrays are not bounds-checked:** `a[n]` on an `n`-element array is undefined behavior.

## 5. Essential Syntax Reference

```c
#include <stdio.h>
#define MAX 10                               /* macro constant */
int add(int a, int b);                       /* prototype */

int main(void)
{
    int n = 0;  double x = 3.5;  char c = 'A';  const int days = 7;
    int a[5] = {1, 2, 3};   char s[] = "text";   int m[2][3] = {{1,2,3},{4,5,6}};
    if (n > 0 && x < 10.0) { ... } else if (n == 0) { ... } else { ... }
    switch (c) { case 'A': ...; break; default: ...; }
    for (int i = 0; i < 5; i++) { ... }      while (cond) { ... }      do { ... } while (cond);
    printf("%d %f %c %s %zu\n", n, x, c, s, sizeof a);
    if (scanf("%d", &n) != 1) { /* handle bad input */ }
    return 0;
}
int add(int a, int b) { return a + b; }
```

| Task | Code |
|---|---|
| Read a line safely | `fgets(buf, sizeof buf, stdin); buf[strcspn(buf, "\n")] = '\0';` |
| String to integer with checks | `long v = strtol(s, &end, 10); if (end == s \|\| *end) /* invalid */` |
| Array length | `sizeof a / sizeof a[0]` (only for real arrays) |
| Compare strings | `strcmp(a, b) == 0` |
| Swap two ints | `int t = a; a = b; b = t;` |

## 6. GCC Compilation Guide

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic program.c -o program            # normal build
gcc -std=c17 -Wall -Wextra -Wpedantic -g program.c -o program         # with debug information
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined program.c -o program   # run-time checks
gcc program.c -o program -lm                                          # link the math library when using <math.h>
./program            # Linux/macOS          program.exe   # Windows (MinGW)
```

| Message | Usually means |
|---|---|
| `expected ';' before ...` | missing semicolon on the **previous** line |
| `implicit declaration of function` | missing `#include` or prototype |
| `format '%d' expects ... but argument has type` | wrong `printf`/`scanf` specifier |
| `undefined reference to ...` | linker cannot find a definition (missing `.c` file or `-lm`) |
| `warning: unused variable` | harmless clutter, remove it |
| `Segmentation fault` | invalid memory access: check indexes, pointers, string sizes |

## 7. Recommended Learning Order

1. Modules 01-05 in order (tools, syntax, types, I/O, operators): about one week each.
2. Modules 06-07 (decisions and loops): do the pattern and number-theory exercises.
3. Module 08 (functions), then Module 09 (arrays) and Module 10 (strings).
4. After each module: read the README, **type** (do not paste) the example, run it, break it on purpose, do the exercises, then answer the interview questions aloud.
5. Do the projects after Module 10; build each from a blank file first and only then compare with the supplied solution.

## 8. Beginner Projects

| Project | What it practices | Platform |
|---|---|---|
| [Simple Calculator](Projects/Simple%20Calculator/README.md) | A command-line calculator that evaluates one `number operator number` expression per line and repeats until the user types `q` | Portable |
| [Number Guessing Game](Projects/Number%20Guessing%20Game/README.md) | The computer picks a secret number from 1 to 100; the player has 7 tries and gets 'too high/low' hints | Portable |
| [Student Marks Calculator](Projects/Student%20Marks%20Calculator/README.md) | Reads marks for up to 10 subjects and prints total, percentage, highest, lowest, grade and pass/fail | Portable |
| [Multiplication Table Generator](Projects/Multiplication%20Table%20Generator/README.md) | Prints the multiplication table of any number up to a chosen multiplier and optionally a formatted N x N grid | Portable |
| [ATM Simulation](Projects/ATM%20Simulation/README.md) | A menu-driven ATM with PIN login (3 attempts), balance, deposit, withdrawal in multiples of 10, and a mini-statement of the last 5 transactions | Portable |
| [Simple Banking System](Projects/Simple%20Banking%20System/README.md) | Create accounts, deposit, withdraw, transfer money and list all balances, using parallel arrays | Portable |
| [Basic Student Record Program](Projects/Basic%20Student%20Record%20Program/README.md) | Stores student roll numbers, names and marks; lists, searches by name (case-insensitive) and shows statistics | Portable |

All projects validate their input and were compiled with `-Wall -Wextra -Wpedantic` and exercised with scripted input; the transcripts in each project README are real program output.

## 9. Beginner Completion Checklist

- [ ] Module 01: Introduction to C Programming (README read, program run, exercises done)
- [ ] Module 02: Basic Syntax and Fundamentals (README read, program run, exercises done)
- [ ] Module 03: Data Types (README read, program run, exercises done)
- [ ] Module 04: Input and Output (README read, program run, exercises done)
- [ ] Module 05: Operators (README read, program run, exercises done)
- [ ] Module 06: Conditional Statements (README read, program run, exercises done)
- [ ] Module 07: Loops and Iteration (README read, program run, exercises done)
- [ ] Module 08: Functions (README read, program run, exercises done)
- [ ] Module 09: Arrays (README read, program run, exercises done)
- [ ] Module 10: Strings (README read, program run, exercises done)
- [ ] All 7 beginner projects built and understood
- [ ] I can compile and fix warnings without help
- [ ] I can explain call by value, the null terminator and why array indexes start at 0

## 10. Readiness Criteria for the Intermediate Level

You are ready for Module 11 when you can, **without looking anything up**:

1. write a function with a prototype, call it, and explain why changing a parameter does not change the caller's variable;
2. read a number and a line of text safely and reject invalid input;
3. write a program that reads up to 100 integers into an array, sorts them and searches for a value;
4. reverse a string in place and count words in a sentence;
5. predict the output of small snippets involving integer division, `++`/`--`, short-circuit evaluation and array indexes;
6. finish a 100-line console program in one sitting with zero compiler warnings.

If two or more are shaky, repeat Modules 08-10 and the projects before continuing: pointers (Module 12) build directly on them.

---

Back to the [course home](../README.md) | Next: [Intermediate](../Intermediate/README.md)
