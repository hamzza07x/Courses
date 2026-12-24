# Module 19: Bitwise Programming

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Computers store everything as bits. Bitwise operators let you inspect and change individual bits for flags, masks, compact data, hardware registers, protocols, hashing and fast arithmetic tricks.

## 2. Learning Objectives

By the end of this module you will be able to:

- Apply `&`, `|`, `^`, `~`, `<<`, `>>`.
- Build masks and set, clear, toggle and check bits.
- Use bit fields and understand their portability limits.
- Pack and unpack data into integers.
- Avoid undefined and implementation-defined bit operations.

## 3. Prerequisites

Modules 03, 05 (data types, operators) and basic binary/hex notation.

## 4. Detailed Conceptual Explanation

### 4.1. Bitwise AND

`a & b` yields 1 in each position where **both** bits are 1. Use it to **mask** (keep selected bits) and to **check** a bit: `x & (1u << n)`.

### 4.2. Bitwise OR

`a | b` yields 1 where **either** bit is 1. Use it to **set** bits and to combine flags.

### 4.3. Bitwise XOR

`a ^ b` yields 1 where the bits **differ**. Use it to **toggle** bits, compare values, compute parity, and (as a curiosity) swap values or simple checksums. `x ^ x == 0`.

### 4.4. Bitwise NOT

`~a` flips every bit. Beware integer promotion: `~uint8_t` is computed as an `int`, so cast the result back. `x & ~mask` clears the bits in `mask`.

### 4.5. Left shift and Right shift

`x << n` multiplies by 2^n for non-overflowing unsigned values; `x >> n` divides by 2^n (unsigned: zeros shifted in). Undefined behavior: shift count negative or >= the (promoted) width. Left-shifting a negative or into the sign bit is undefined; right-shifting a negative value is implementation-defined. **Use unsigned types.**

### 4.6. Bit masking

A **mask** is a value whose 1-bits select positions: `0x0F` selects the low nibble, `(1u << n)` selects bit n, `((1u << w) - 1u) << p` selects a field of width w at position p. Extract a field with `(x >> p) & ((1u << w) - 1u)`.

### 4.7. Setting bits, Clearing bits, Toggling bits and Checking bits

Set: `x |= (1u << n)`. Clear: `x &= ~(1u << n)`. Toggle: `x ^= (1u << n)`. Check: `(x >> n) & 1u`. Wrap in macros or small `static inline` functions and cast back to narrow types.

### 4.8. Bit fields

`struct { unsigned day : 5; unsigned month : 4; };` declares members with an explicit width in bits. Convenient, but **layout, order and alignment are implementation-defined**, so never use them for portable file or network formats; use shifts and masks instead. Use `unsigned int` (or `_Bool`, `signed int`) as the base type.

### 4.9. Practical bitwise applications

Permission and option flags (`rwx`), counting set bits (Kernighan: `v &= v - 1`), power-of-two test (`v && !(v & (v-1))`), odd/even (`n & 1`), fast multiply/divide by powers of two, packing RGB colors, hardware register manipulation, bitsets/Bloom filters, simple hashes and parity, protocol headers (with endianness handled explicitly).

## 5. Syntax and Rules

```c
x |=  (1u << n);     /* set    */
x &= ~(1u << n);     /* clear  */
x ^=  (1u << n);     /* toggle */
bit = (x >> n) & 1u; /* check  */
field = (x >> p) & ((1u << w) - 1u);
struct { unsigned a : 3; unsigned b : 5; } bf;
```
Precedence trap: `x & 1 == 0` means `x & (1 == 0)`. Write `(x & 1) == 0`.

## 6. Practical Examples

```c
uint32_t rgb = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
uint8_t green = (rgb >> 8) & 0xFF;
```

## 7. Source Code Explanation

The file [`bitwise_programming.c`](bitwise_programming.c) is the runnable companion to this README.

`print_bits` shows 8-bit patterns. The first block applies each operator to `0xCA` and `0x6D`. The next block uses the `SET_BIT/CLEAR_BIT/TOGGLE_BIT/CHECK_BIT` macros and masking of nibbles. Then: permission flags, Kernighan bit counting, power-of-two test, an XOR swap (educational only), RGB packing/unpacking, and a bit-field date with a warning about portability.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic bitwise_programming.c -o bitwise_programming
./bitwise_programming
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g bitwise_programming.c -o bitwise_programming
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined bitwise_programming.c -o bitwise_programming_san
./bitwise_programming_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `bitwise_programming.exe`; run it as `./bitwise_programming.exe` (or `bitwise_programming.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== operators ===
a              = 11001010  (202, 0xCA)
b              = 01101101  (109, 0x6D)
a & b          = 01001000  ( 72, 0x48)
a | b          = 11101111  (239, 0xEF)
a ^ b          = 10100111  (167, 0xA7)
~a             = 00110101  ( 53, 0x35)
a << 2         = 00101000  ( 40, 0x28)
a >> 3         = 00011001  ( 25, 0x19)

=== set / clear / toggle / check ===
set bit 3      = 00001000  (  8, 0x08)
set bit 0      = 00001001  (  9, 0x09)
toggle bit 7   = 10001001  (137, 0x89)
clear bit 3    = 10000001  (129, 0x81)
check bit 0 = 1, bit 3 = 0
mask 0x0F of 0xB7 = 0x7, high nibble = 0xB

=== practical applications ===
permissions rw-: rw-
set bits in 0xF0F0 = 8; is_power_of_two(64)=1 (96)=0
n & 1 tests odd: 7 -> 1, 8 -> 0; x << 3 == x*8: 1
XOR swap: x=30 y=12
packed RGB = 0xC86432 -> r=200 g=100 b=50

=== bit fields ===
date 25-12-2026 stored in sizeof=4 bytes (layout is implementation-defined; do not use for portable file formats)

Warnings: shifting by >= width or a negative count is undefined; shifting a negative value or into the sign bit is undefined/implementation-defined.
```

## 10. Common Mistakes

**1. Using signed types**  
Shifts/`~` on negatives are undefined or implementation-defined.

**2. Forgetting `1u`**  
`1 << 31` overflows a signed int. Use `1u << n`.

**3. `&` vs `&&`**  
Bitwise is not logical.

**4. Precedence**  
`x & mask == 0` is wrong.

**5. Shifting by too much**  
Count >= width is undefined.

## 11. Best Practices

- Use unsigned or `<stdint.h>` fixed-width types.
- Use `1u`/`UINT32_C(1)` for masks.
- Parenthesize bit expressions.
- Name masks with `enum`/`#define`.
- Don't use bit fields for external formats.
- Cast narrow results back after `~`/shifts.

## 12. Practice Exercises

### Beginner (5)

1. Print an integer in binary.
   *Hint: Loop from the top bit.*
2. Check if a number is odd with `&`.
   *Hint: `n & 1`.*
3. Set, clear and toggle bit 5 of a byte.
   *Hint: Macros.*
4. Count set bits.
   *Hint: Shift loop.*
5. Multiply by 8 and divide by 4 using shifts.
   *Hint: `<<3`, `>>2`.*

### Intermediate (3)

6. Check whether a number is a power of two.
   *Hint: `n & (n-1)`.*
7. Swap the nibbles of a byte.
   *Hint: Mask and shift.*
8. Pack day/month/year into 16 bits with shifts and unpack.
   *Hint: Masks.*

### Challenging (2)

9. Reverse the bits of a 32-bit integer in O(log n) steps.
   *Hint: Swap halves recursively.*
10. Implement a bitset ADT (`set`, `clear`, `test`, `count`) over an array of `uint64_t`.
   *Hint: Index = n/64, bit = n%64.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Difference between `&` and `&&`?
2. How do you set bit n?
3. How do you clear bit n?
4. What is XOR good for?
5. Why use unsigned for bit ops?
6. What is undefined about shifts?
7. What is `n & (n-1)`?
8. Are bit fields portable?
9. What does `~0u` give?
10. Operator precedence trap with `&`?

### Answers

1. Bitwise per bit vs logical on truth values.
2. `x |= 1u << n`.
3. `x &= ~(1u << n)`.
4. Toggling, difference detection, parity.
5. Avoid undefined/implementation-defined signed behavior.
6. Count negative or >= width; left shift overflow of signed values.
7. Clears the lowest set bit.
8. Layout is implementation-defined.
9. All bits set.
10. `==` binds tighter than `&`.

## 14. Quick Revision

- `& | ^ ~ << >>`; use unsigned.
- set `|=`, clear `&= ~`, toggle `^=`, check `>> & 1`.
- Masks select bits.
- Shifts: count must be < width.
- Bit fields are non-portable.
- Parenthesize bitwise expressions.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
