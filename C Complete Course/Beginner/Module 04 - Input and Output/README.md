# Module 04: Input and Output

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Programs become useful when they communicate. This module covers the standard library functions that print to the screen and read from the keyboard, and, more importantly, how to read input safely. Most real-world security bugs in C start with careless input handling.

## 2. Learning Objectives

By the end of this module you will be able to:

- Print formatted output with `printf` using the right format specifiers.
- Read values with `scanf` and always check its return value.
- Read characters and lines with `getchar`, `putchar`, `fgets` and `puts`.
- Validate numeric input with `fgets` + `strtol`.
- Recognize and fix common input/output mistakes.

## 3. Prerequisites

Modules 01-03 (compiling, variables, data types).

## 4. Detailed Conceptual Explanation

### 4.1. printf()

`int printf(const char *format, ...)` writes formatted text to standard output and returns the number of characters printed. The format string contains literal text and **conversion specifications** that begin with `%`. Output is usually line-buffered: it appears when a newline is printed or the buffer is flushed (`fflush(stdout)`).

### 4.2. Format specifiers

`%d` int, `%i` int, `%u` unsigned, `%ld`/`%lld` long/long long, `%f` double, `%e` scientific, `%g` shortest, `%c` char, `%s` string, `%x`/`%X` hex, `%o` octal, `%p` pointer (cast to `void *`), `%zu` size_t, `%%` literal percent. Flags and widths: `%5d` width 5, `%-5d` left-aligned, `%05d` zero-padded, `%.2f` two decimals, `%8.3f` width 8 and 3 decimals. The specifier must match the argument type, otherwise behavior is undefined.

### 4.3. Escape characters

Inside the format string, `\n`, `\t`, `\\`, `\"` and `%%` print newline, tab, backslash, quote and percent.

### 4.4. scanf()

`int scanf(const char *format, ...)` reads formatted input and returns the number of items successfully assigned (or EOF). Pass **addresses** (`&age`) for numbers; arrays decay to addresses, so no `&` for `name`. **Always** check the return value, and **always** give `%s` a width (`%19s` for `char name[20]`). `scanf` stops at whitespace with `%s` and leaves the newline in the buffer, which breaks a later `fgets`/`getchar`.

### 4.5. getchar() and putchar()

`int getchar(void)` reads one character and returns it as an `int` (so it can also return `EOF`); `int putchar(int c)` writes one character. Store the result of `getchar` in an `int`, never in a `char`.

### 4.6. fgets() and puts()

`char *fgets(char *buf, int size, FILE *stream)` reads at most `size-1` characters, stops after a newline (which is kept) and always appends `\0`. It returns `NULL` on EOF or error. `puts(s)` prints the string and adds a newline. `gets()` was removed in C11 because it cannot be used safely: **never use it**.

### 4.7. Input validation

Never trust input. Pattern: read a whole line with `fgets`, convert with `strtol`/`strtod` (check `end` pointer, `errno == ERANGE`, trailing garbage), then check the range. This is more robust than `scanf("%d")`, which leaves bad characters in the buffer.

### 4.8. Common input/output mistakes

Forgetting `&` in scanf; `%d` for a double; unchecked scanf; unbounded `%s`; mixing `scanf` and `fgets` without flushing the newline; storing `getchar()` in `char`; missing `\n` so the prompt/output is not flushed; using `gets`.

## 5. Syntax and Rules

```c
printf("%-10s|%5d|%8.2f\n", name, qty, price);
if (scanf("%d %lf", &i, &d) != 2) { /* handle bad input */ }
int c = getchar();            /* int! */
fgets(buf, sizeof buf, stdin);
buf[strcspn(buf, "\n")] = '\0';   /* strip the newline */
```

## 6. Practical Examples

```c
char line[64]; char *end;
if (fgets(line, sizeof line, stdin)) {
    long v = strtol(line, &end, 10);
    if (end == line) puts("not a number");
    else printf("%ld\n", v);
}
```

## 7. Source Code Explanation

The file [`input_and_output.c`](input_and_output.c) is the runnable companion to this README.

`demo_printf` shows many specifiers and widths. `demo_scanf` reads a bounded name, an int and a double and reports how many converted, then `flush_line` clears the newline. `demo_fgets_puts` reads a full line. `demo_getchar_putchar` reads one character into an `int`. `read_int` + `demo_validation` implement the `fgets`/`strtol` validation pattern: the sample input contains `xyz` and `12x` (both rejected) and `42` (accepted).

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic input_and_output.c -o input_and_output
./input_and_output
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g input_and_output.c -o input_and_output
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined input_and_output.c -o input_and_output_san
./input_and_output_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `input_and_output.exe`; run it as `./input_and_output.exe` (or `input_and_output.exe` in cmd.exe).

This program reads from standard input. The output below was produced with this input:

```text
Alice 21 1.68
Hello C programmers!
xyz
abc
12x
42
```

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== Demo 1: printf and format specifiers ===
int -42 | unsigned 42 | hex ff | octal 10 | char Z
float 3.141590 | 2 decimals 2.72 | scientific 1.234568e+04 | width [   3.142] | left [42      ]|
string text | size_t 4 | pointer-free %: 100%

=== Demo 2: scanf with return-value checking ===
scanf converted 3 item(s): name=Alice age=21 height=1.68

=== Demo 3: fgets and puts ===
You typed a full line (spaces preserved):
Hello C programmers!

=== Demo 4: getchar and putchar ===
First char read: x

=== Demo 5: input validation ===
Enter an integer: Invalid input (attempt 1), try again.
Enter an integer: Invalid input (attempt 2), try again.
Enter an integer: Accepted 42
```

## 10. Common Mistakes

**1. Missing `&` in scanf**  
`scanf("%d", age)` passes the value as an address: undefined behavior. Use `&age`.

**2. Unbounded `%s`**  
`scanf("%s", name)` can overflow. Use `%19s` or `fgets`.

**3. Leftover newline**  
After `scanf("%d")` the `\n` remains, so the next `fgets` returns an empty line. Flush the line.

**4. `char c = getchar();`**  
`EOF` cannot be detected reliably. Use `int`.

**5. Specifier mismatch**  
`printf("%d", 3.5)` is undefined behavior.

## 11. Best Practices

- Check every `scanf` return value.
- Prefer `fgets` + `strtol`/`strtod` for numbers.
- Bound every `%s` or avoid it.
- Never use `gets`.
- End prompts with a newline or call `fflush(stdout)`.
- Compile with warnings: GCC checks printf/scanf formats.

## 12. Practice Exercises

### Beginner (5)

1. Print a price table with aligned columns using width and precision.
   *Hint: `%-10s %8.2f`.*
2. Read two integers and print their sum; check scanf's result.
   *Hint: Compare to 2.*
3. Read a character and print the next character.
   *Hint: `c + 1`.*
4. Read a full line with spaces and print it with puts.
   *Hint: fgets.*
5. Print an integer in decimal, hex and octal.
   *Hint: %d %x %o.*

### Intermediate (3)

6. Write `read_double(prompt, &out)` using fgets+strtod with full validation.
   *Hint: Same pattern as read_int.*
7. Read numbers until EOF and print the count and average.
   *Hint: `while (scanf(...) == 1)`.*
8. Write a menu loop that rejects non-numeric choices without infinite looping.
   *Hint: Discard bad lines.*

### Challenging (2)

9. Implement `read_line_dynamic()` that reads an arbitrarily long line into a malloc'd buffer.
   *Hint: Grow with realloc until newline.*
10. Write a mini `scanf` replacement that parses `"%d,%d"` safely.
   *Hint: Use strtol twice.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does `scanf` return?
2. Why is `gets` removed?
3. Why must `getchar` result be `int`?
4. What does `fgets` do with the newline?
5. How do you print a `size_t`?
6. What is the difference between `puts` and `printf`?
7. What happens if printf specifier and argument type mismatch?
8. How do you stop scanf `%s` overflow?
9. Why might output not appear before a crash?
10. How do you read a line then check it is a number?

### Answers

1. Number of successful conversions, or EOF.
2. It cannot limit input length: guaranteed buffer overflow risk.
3. To distinguish EOF (-1) from valid character values.
4. Keeps it in the buffer if it fits.
5. `%zu`.
6. `puts` writes a string plus newline with no formatting.
7. Undefined behavior.
8. Use a width: `%19s` for a 20-byte buffer.
9. stdout is buffered; flush with `fflush` or print a newline on a terminal.
10. `fgets` then `strtol` with end-pointer and `errno` checks.

## 14. Quick Revision

- Match specifier to type.
- Check scanf's return; bound `%s`.
- Prefer fgets + strtol.
- getchar returns int.
- Never use gets.
- Flush leftover newline when mixing input functions.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
