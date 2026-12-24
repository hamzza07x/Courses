# Module 02: Basic Syntax and Fundamentals

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Syntax is the grammar of C. This module gives you the vocabulary: names, values, comments and the smallest units the compiler recognizes (tokens). Getting these right removes most beginner errors.

## 2. Learning Objectives

By the end of this module you will be able to:

- List the C keywords you will meet and explain what makes a valid identifier.
- Declare variables and define constants with `const`, `#define` and `enum`.
- Apply naming conventions that make code readable.
- Write single-line and block comments correctly.
- Distinguish statements from expressions.
- Use escape sequences and describe C character sets and tokens.

## 3. Prerequisites

Module 01: you can compile and run a program.

## 4. Detailed Conceptual Explanation

### 4.1. Keywords and identifiers

**Keywords** are reserved words with fixed meaning (`int`, `if`, `return`, `while`, `struct`, ...). C17 has 44 of them. **Identifiers** are names you choose for variables, functions and types: they contain letters, digits and `_`, cannot start with a digit, are case-sensitive, and cannot be keywords. Names beginning with `_` plus an uppercase letter, or with `__`, are reserved for the implementation.

### 4.2. Variables and constants

A **variable** is named storage whose value can change; it must be **declared** with a type (`int age;`) and should be **initialized** (`int age = 0;`). A **constant** cannot change: use `const` (typed, read-only object), `#define` (text substitution, no type) or `enum` (integer constants). Prefer `const` or `enum` over `#define` for typed constants.

### 4.3. Naming conventions

Use meaningful names. Common style: `snake_case` for variables/functions (`student_count`), `UPPER_SNAKE_CASE` for macros/constants, `PascalCase` or `snake_case_t` for types. Avoid single letters except loop counters. Be consistent across the project.

### 4.4. Comments in C

`/* block comment */` works in all standards and does not nest. `// line comment` is allowed since C99. Comments are removed before compilation (replaced with one space). Comment *why*, not *what*.

### 4.5. Statements and expressions

An **expression** produces a value (`a * b + 2`, `x > 3`). A **statement** performs an action: declaration, expression statement (`x = 5;`), compound statement `{ ... }`, selection, iteration, jump, or the null statement `;`. Every simple statement ends with `;`.

### 4.6. Escape sequences

Special characters written with a backslash: `\n` newline, `\t` tab, `\\` backslash, `\"` double quote, `\'` single quote, `\0` null character, `\a` alert, `\r` carriage return, `\xHH` hex, `\ooo` octal. In `printf`, write `%%` to print a percent sign.

### 4.7. Character sets

The **source character set** is what you type in code; the **execution character set** is what the program works with at run time. Most systems use ASCII or UTF-8 (ASCII-compatible). C guarantees only that `'0'..'9'` are contiguous; letters are NOT guaranteed contiguous (EBCDIC), so don't assume `'a'+25 == 'z'` for portability.

### 4.8. Tokens in C

The compiler first splits source into **tokens**, the smallest meaningful units: keywords, identifiers, constants, string literals, operators and punctuators. `int total = 10;` has five tokens: `int`, `total`, `=`, `10`, `;`. Whitespace separates tokens but is otherwise ignored.

## 5. Syntax and Rules

```c
type identifier;                  /* declaration */
type identifier = value;          /* declaration + initialization */
const type NAME = value;          /* read-only object */
#define NAME replacement          /* macro constant (no ; at the end!) */
enum { NAME = value };            /* integer constant */
/* block */   // line (C99+)
```

## 6. Practical Examples

```c
#include <stdio.h>
#define MAX 100
int main(void)
{
    const double rate = 0.15;
    int price = 200;
    printf("Tax: %.2f (max %d)\n", price * rate, MAX);
    return 0;
}
```

## 7. Source Code Explanation

The file [`basic_syntax_and_fundamentals.c`](basic_syntax_and_fundamentals.c) is the runnable companion to this README.

Six demos: identifier rules (with illegal forms commented out), variables and the three kinds of constants, statements vs expressions (including a null statement and a nested block), escape sequences, characters as numbers, and a token breakdown of one declaration.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic basic_syntax_and_fundamentals.c -o basic_syntax_and_fundamentals
./basic_syntax_and_fundamentals
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g basic_syntax_and_fundamentals.c -o basic_syntax_and_fundamentals
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined basic_syntax_and_fundamentals.c -o basic_syntax_and_fundamentals_san
./basic_syntax_and_fundamentals_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `basic_syntax_and_fundamentals.exe`; run it as `./basic_syntax_and_fundamentals.exe` (or `basic_syntax_and_fundamentals.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== Demo 1: identifiers ===
student_count=12 _hidden=1 value2=2
C is case-sensitive: Total and total are different names.

=== Demo 2: variables and constants ===
age=20 PI_APPROX=3.14159 DAYS_IN_WEEK=7 MAX_STUDENTS=30

=== Demo 3: statements and expressions ===
a*b+2+1 = 18, inner = 36
The expression (a > b) has value 1 (true is 1)

=== Demo 4: escape sequences ===
Tab:	| Quote: " | Backslash: \ | Percent: % | Apostrophe: '
Hex escape \x41 = A, octal escape \101 = A
Two lines:
second line

=== Demo 5: character set ===
'A' has the code 65 on this system
Letters after 'A': B C D
Digit char '7' minus '0' = 7 (digits are contiguous in every C charset)

=== Demo 6: tokens ===
String literal token with total=10, plus the comment above is NOT a token (removed early).
Categories: keywords, identifiers, constants, string literals, operators, punctuators.
```

## 10. Common Mistakes

**1. Using a keyword as a name**  
`int float;` is rejected. Pick another name.

**2. Uninitialized variable**  
`int x; printf("%d", x);` reads an indeterminate value (undefined behavior for some cases). Initialize at declaration.

**3. `#define MAX 100;`**  
The `;` becomes part of the replacement and breaks expressions like `MAX + 1`.

**4. Assuming `/* */` comments nest**  
They don't: the first `*/` ends the comment.

**5. Confusing `=` and `==`**  
`=` assigns, `==` compares.

## 11. Best Practices

- Initialize every variable when you declare it.
- Prefer `const` and `enum` to `#define` for typed values.
- Choose descriptive names and one naming style.
- Comment intent, not obvious mechanics.
- Declare variables in the smallest scope (C99 allows mid-block declarations).

## 12. Practice Exercises

### Beginner (5)

1. List five keywords and five valid identifiers; explain two invalid ones.
   *Hint: Names cannot start with a digit.*
2. Declare an `int`, a `double`, and a `char`, initialize them and print them.
   *Hint: Use %d %f %c.*
3. Define a `const` for the number of days in a week and print it.
   *Hint: `const int`.*
4. Print a message containing a tab, a quote and a backslash.
   *Hint: Escapes.*
5. Print the numeric codes for 'a', 'A' and '0'.
   *Hint: `printf("%d", 'a')`.*

### Intermediate (3)

6. Show that `#define SQUARE(x) x*x` and `const` behave differently when used as `SQUARE(1+2)`.
   *Hint: Expand by hand.*
7. Write a program that converts the character 'a'-'z' to uppercase using arithmetic and explain why this is not portable to all charsets.
   *Hint: `c - 'a' + 'A'`.*
8. Annotate a 10-line program by labeling every token category.
   *Hint: Use comments.*

### Challenging (2)

9. Find all reserved identifier forms (underscore rules) in the C17 standard draft and write a checker for identifier validity (keywords + syntax).
   *Hint: Use a keyword table.*
10. Write a tiny tokenizer in C that splits `int total = 10;` into token types.
   *Hint: State machine over characters.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is an identifier?
2. Is `Count` the same as `count`?
3. Difference between declaration and definition of a variable?
4. What does `const` guarantee?
5. Why prefer `enum`/`const` to `#define`?
6. What is a token?
7. Do `//` comments exist in C89?
8. What is a null statement?
9. What does `\0` represent?
10. Can an identifier begin with an underscore?

### Answers

1. A programmer-chosen name for a variable, function, type, label or macro.
2. No, C is case-sensitive.
3. A declaration introduces the name and type; a definition also allocates storage (local `int x;` does both).
4. The object cannot be modified through that name; modifying it is a compile error (or undefined behavior via a cast).
5. They have types, scope and debugger visibility; macros are plain text substitution.
6. The smallest lexical element: keyword, identifier, constant, string literal, operator, punctuator.
7. No, standardized in C99 (many compilers allowed them earlier as an extension).
8. A lone `;`, e.g. an empty loop body.
9. The null character (value 0), the terminator of C strings.
10. Yes, but use it carefully; `_` followed by uppercase or `__` is reserved.

## 14. Quick Revision

- Identifiers: letters, digits, `_`; not starting with a digit; not a keyword.
- Initialize variables; use `const`/`enum` for constants.
- `/* */` and `//` comments; they don't nest/are removed early.
- Expression = value; statement = action ending in `;`.
- Escapes: `\n \t \\ \" \0 %%`.
- Tokens are the compiler's smallest units.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
