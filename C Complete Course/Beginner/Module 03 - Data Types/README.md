# Module 03: Data Types

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Every value in C has a type, and the type decides how many bytes it uses, which operations are legal, and how bit patterns are interpreted. Misunderstanding types causes many real-world bugs, from truncation to integer overflow.

## 2. Learning Objectives

By the end of this module you will be able to:

- Choose the right basic type for a value.
- Apply `signed`, `unsigned`, `short`, `long` modifiers.
- Use `sizeof` and the `<limits.h>`/`<float.h>`/`<stdint.h>` headers instead of guessing sizes.
- Predict the result of implicit conversions and apply explicit casts.
- Explain why floating-point results are approximate.

## 3. Prerequisites

Modules 01-02 (compiling, variables, constants).

## 4. Detailed Conceptual Explanation

### 4.1. Basic data types

The basic types are `char`, `int`, `float`, `double` and `void`. Integer types (`char`, `short`, `int`, `long`, `long long`) hold whole numbers; floating types (`float`, `double`, `long double`) hold approximations of real numbers. C99 adds `_Bool` (`bool` via `<stdbool.h>`; keyword in C23).

### 4.2. int

The natural integer type, usually 4 bytes (at least 16 bits guaranteed, range at least -32767..32767). Print with `%d`. Signed overflow is **undefined behavior**.

### 4.3. float and double

`float` is single precision (about 6-7 decimal digits), `double` is double precision (about 15-16 digits) and is the default type of a literal such as `3.14`. Use `double` unless memory forces `float`. `long double` has at least double precision. Print `double` with `%f`/`%lf` (in printf both mean double), read with `%lf` in scanf.

### 4.4. char

A `char` holds one byte, typically a character code. Whether plain `char` is signed or unsigned is implementation-defined. `sizeof(char)` is always 1 by definition. Print with `%c` (character) or `%d` (numeric value).

### 4.5. void

`void` means 'no value'. Use it for functions that return nothing (`void f(void)`), for empty parameter lists, and for generic pointers (`void *`). You cannot declare a variable of type `void`.

### 4.6. Type modifiers: signed and unsigned, short and long

`signed`/`unsigned` choose whether negative values are allowed (unsigned: 0..2^N-1, wraps around modulo 2^N, well-defined). `short` and `long`/`long long` request smaller/larger integers. Guarantees: `short` >= 16 bits, `int` >= 16, `long` >= 32, `long long` >= 64 bits, and `sizeof(short) <= sizeof(int) <= sizeof(long) <= sizeof(long long)`. Use `<stdint.h>` (`int32_t`, `uint8_t`, `int64_t`) when you need exact widths.

### 4.7. sizeof operator

`sizeof` yields the size in bytes as `size_t` (print with `%zu`). It works on types (`sizeof(int)`) and expressions (`sizeof x`). It is computed at compile time (except for variable-length arrays). Sizes vary by platform (LP64 Linux: long is 8 bytes; 64-bit Windows: long is 4).

### 4.8. Type conversion

Conversion between types is either **implicit** (done by the compiler) or **explicit** (you write a cast).

### 4.9. Implicit type conversion

Integer promotions raise `char`/`short` to `int` in expressions; the *usual arithmetic conversions* convert both operands to a common type (int -> unsigned -> long -> float -> double). Danger: mixing signed and unsigned (`-1 < 1u` is false). Assigning a wider type to a narrower one may lose data.

### 4.10. Explicit type casting

`(type)expression` forces a conversion: `(double)a / b` avoids integer division. Casting a double to int truncates toward zero. Casts silence warnings: use them deliberately, not to hide bugs.

### 4.11. Integer and floating-point representation (introduction)

Integers are stored in binary; signed integers almost universally use **two's complement** (mandatory in C23). Floating-point numbers follow (usually) **IEEE 754**: sign bit, exponent, mantissa. Many decimal fractions (0.1) have no exact binary form, so `0.1 + 0.2 != 0.3`. Compare floats with a tolerance, never `==`.

## 5. Syntax and Rules

```c
unsigned long long big = 18446744073709551615ULL;   /* suffixes: U, L, LL, F */
float f = 3.5f;  double d = 3.5;  char c = 'x';
size_t n = sizeof(int);                              /* print with %zu */
int  i = (int)3.99;                                  /* explicit cast: 3 */
```
| Type | printf | scanf |
|---|---|---|
| int | `%d` | `%d` |
| unsigned | `%u` | `%u` |
| long / long long | `%ld` / `%lld` | `%ld` / `%lld` |
| float / double | `%f` | `%f` / `%lf` |
| char | `%c` | `%c` |
| size_t | `%zu` | `%zu` |

## 6. Practical Examples

```c
double avg = (double)total / count;   /* correct average */
unsigned char level = 250;
level += 10;                          /* wraps to 4 (defined for unsigned) */
```

## 7. Source Code Explanation

The file [`data_types.c`](data_types.c) is the runnable companion to this README.

`demo_sizes` prints `sizeof` of each type. `demo_limits` prints ranges from the standard headers. `demo_fixed_width` uses `int32_t` and `PRId32` macros. `demo_signed_unsigned` shows defined unsigned wrap-around and warns about signed overflow. `demo_conversions` shows integer division, promotion, casting and truncation. `demo_float_repr` shows the 0.1+0.2 problem and tolerance comparison.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic data_types.c -o data_types
./data_types
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g data_types.c -o data_types
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined data_types.c -o data_types_san
./data_types_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `data_types.exe`; run it as `./data_types.exe` (or `data_types.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== Demo 1: sizeof (bytes) ===
char=1 short=2 int=4 long=8 long long=8
float=4 double=8 long double=16
void* (pointer)=8

=== Demo 2: ranges from <limits.h> and <float.h> ===
signed char  : -128 .. 127
unsigned char: 0 .. 255
short        : -32768 .. 32767
unsigned int : 0 .. 4294967295
int          : -2147483648 .. 2147483647
long long    : -9223372036854775808 .. 9223372036854775807
float  max=3.402823e+38 digits=6 epsilon=1.192093e-07
double max=1.797693e+308 digits=15 epsilon=2.220446e-16

=== Demo 3: fixed-width types from <stdint.h> ===
int32_t max = 2147483647, uint8_t max = 255
These have EXACT sizes, ideal for binary formats and hardware registers.

=== Demo 4: signed vs unsigned ===
0u - 1 = 4294967295 (wraps around, well-defined)
Signed overflow (INT_MAX + 1) is UNDEFINED behavior: never rely on it.
(signed char)-1 viewed as unsigned char = 255

=== Demo 5: implicit and explicit conversion ===
7 / 2         = 3   (integer division)
7 / 2.0       = 3.50 (b promoted implicitly to double)
(double)7 / 2 = 3.50 (explicit cast)
(double)(7 / 2) = 3.00 (cast applied too late!)
(int)3.99 = 3 (truncation toward zero)
'A' + 1 = 66 -> 'B'

=== Demo 6: floating-point representation (introduction) ===
0.1 + 0.2 = 0.30000000000000004 (not exactly 0.3: binary fractions)
x == 0.3 ? no
|x - 0.3| < DBL_EPSILON ? yes (compare with a tolerance)
float has about 6 significant decimal digits; 16777217.0f is stored as 16777216.0
```

## 10. Common Mistakes

**1. Integer division surprise**  
`5/2` is 2. Make one operand floating: `5/2.0`.

**2. Casting too late**  
`(double)(a/b)` divides first. Use `(double)a/b`.

**3. Assuming sizes**  
Never hard-code `4` for `sizeof(int)`; use `sizeof`.

**4. Wrong format specifier**  
`%d` with a `long` or `double` is undefined behavior. Match the type.

**5. Comparing floats with ==**  
Compare with `fabs(a-b) < tolerance`.

## 11. Best Practices

- Use `sizeof` and standard limits macros; never hard-code sizes.
- Use `size_t` for sizes and counts, `double` for real numbers.
- Use fixed-width types for file formats and hardware.
- Enable `-Wconversion` to find silent narrowing.
- Don't mix signed and unsigned in comparisons.

## 12. Practice Exercises

### Beginner (5)

1. Print the size of every basic type on your machine.
   *Hint: `%zu`.*
2. Print INT_MAX and INT_MIN.
   *Hint: `<limits.h>`.*
3. Convert 7/2 to 3.5 using a cast.
   *Hint: `(double)7/2`.*
4. Store 3.99 in an int and print it.
   *Hint: Truncation.*
5. Print 'A' as a char and as a number.
   *Hint: `%c` and `%d`.*

### Intermediate (3)

6. Show unsigned wrap-around with `unsigned char` counting from 250 to 260.
   *Hint: Print each step.*
7. Demonstrate `-1 < 1u` and explain the result.
   *Hint: Usual arithmetic conversions.*
8. Sum 0.1 ten times in a `double` and compare to 1.0 using exact and tolerance comparison.
   *Hint: `fabs`, `DBL_EPSILON`.*

### Challenging (2)

9. Write a program that prints the binary representation of a `float` by copying its bytes into a `uint32_t` with `memcpy`, then decode sign/exponent/mantissa.
   *Hint: Why memcpy and not a pointer cast?*
10. Write `safe_add(int,int,int*)` that detects signed overflow without invoking UB.
   *Hint: Check against INT_MAX/INT_MIN before adding.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is the guaranteed minimum range of `int`?
2. Is `char` signed or unsigned?
3. What does `sizeof(char)` return?
4. What happens on signed integer overflow?
5. What happens on unsigned overflow?
6. Why does `0.1+0.2 != 0.3`?
7. Which type does `sizeof` return?
8. What is integer promotion?
9. Why use `int32_t`?
10. How does casting double to int round?

### Answers

1. At least -32767..32767 (16 bits).
2. Implementation-defined.
3. Always 1.
4. Undefined behavior.
5. It wraps modulo 2^N (well-defined).
6. Binary floating point cannot represent these decimals exactly.
7. `size_t`, an unsigned integer type.
8. `char`/`short` operands are converted to `int` (or unsigned int) before arithmetic.
9. It guarantees exactly 32 bits (where available).
10. It truncates toward zero, it does not round.

## 14. Quick Revision

- Sizes are implementation-defined: use `sizeof`, limits headers, `<stdint.h>`.
- Signed overflow is UB; unsigned wraps.
- Integer division truncates; cast an operand to get real division.
- `float`/`double` are approximate; compare with tolerance.
- Implicit conversions follow promotion and usual arithmetic conversions.
- `void` = no value / generic pointer.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
