# Module 15: Unions and Enumerations

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Unions let several members share the same memory, saving space and allowing different views of the same bytes. Enumerations give names to integer constants, replacing 'magic numbers'. Together with `typedef` they let you model data that can be one of several kinds.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare, initialize and access unions.
- Contrast structures and unions in memory use.
- Explain memory sharing and the role of a tag field.
- Declare enumerations and use their constants, including as bit flags.
- Use `typedef` with `union` and `enum`.
- Apply unions/enums in practical designs.

## 3. Prerequisites

Module 14 (structures).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to unions and Union declaration and initialization

A `union` declares several members, but only one value is stored at a time: all members start at the same address. `union Number { int i; float f; };`. Initialize the first member positionally (`{5}`) or any member with a designator (`{.f = 0.5f}`).

### 4.2. Accessing union members

Use `.` or `->` as with structs. Reading a member other than the one last written reinterprets the bytes: C11 and later allow this (the value is implementation-defined representation), while C++ does not. Prefer `memcpy` for portable type punning.

### 4.3. Structure vs union

A structure stores **all** members one after another (size >= sum). A union stores **one** at a time (size = largest member, plus padding). Use structs for records and unions when alternatives are mutually exclusive.

### 4.4. Memory sharing in unions

Writing one member overwrites the others. The program must remember which member is active: the standard solution is a **tagged union** (a struct with a `kind` field and an anonymous/named union). Unions are also used to inspect bytes, e.g. checking endianness.

### 4.5. Enumerations (enum) and Enum constants

`enum Color { RED, GREEN, BLUE };` creates integer constants starting at 0 (each next = previous + 1, unless set explicitly). The constants are of type `int` and live in the enclosing scope. An enum object is stored as an implementation-chosen integer type. C does **not** enforce that a variable holds only listed values.

### 4.6. typedef

`typedef enum {...} Color;` and `typedef union {...} Value;` create short type names. Combine with tagged unions for variant data.

### 4.7. Practical applications

Tagged unions for shapes, tokens, JSON-like values and protocol messages; `enum` for states in a state machine, error codes and option flags (powers of two combined with `|`); unions for hardware register views and byte-level inspection; saving memory in tiny embedded structures.

## 5. Syntax and Rules

```c
union U { int i; float f; char c; };    union U u = {.f = 1.5f};
enum State { IDLE, RUNNING = 10, DONE };  /* 0, 10, 11 */
typedef enum { FLAG_A = 1u << 0, FLAG_B = 1u << 1 } Flags;
struct Tagged { enum Kind k; union { int i; double d; } u; };
```

## 6. Practical Examples

```c
typedef struct { enum { T_INT, T_DBL } kind; union { int i; double d; } v; } Value;
Value x = { .kind = T_DBL, .v.d = 2.5 };
```

## 7. Source Code Explanation

The file [`unions_and_enumerations.c`](unions_and_enumerations.c) is the runnable companion to this README.

`demo_union` prints sizes of a union and an equivalent struct, reinterprets the bit pattern `0x3F800000` as a float (1.0), and checks endianness with `memcpy`. `demo_tagged_union` stores circles and rectangles in one `Shape` type and computes areas. `demo_enum` shows auto-numbering, `typedef enum`, iterating with a `COUNT` sentinel, bit flags, and a warning that enums are not type-safe.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic unions_and_enumerations.c -o unions_and_enumerations
./unions_and_enumerations
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g unions_and_enumerations.c -o unions_and_enumerations
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined unions_and_enumerations.c -o unions_and_enumerations_san
./unions_and_enumerations_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `unions_and_enumerations.exe`; run it as `./unions_and_enumerations.exe` (or `unions_and_enumerations.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== union: one block of memory, many views ===
sizeof(union)=4 sizeof(struct)=12 (union is the size of its largest member)
n.i = 0x3F800000, reading n.f = 1.00 (type punning through a union is allowed in C11+; only the last-written member is guaranteed meaningful by the strictest reading)
after n.f = 2.0f, n.i = 0x40000000
designated init .f=0.5 -> f=0.5
byte order check (endianness): first byte = 0x04 -> little-endian

=== tagged union ===
shape 0 (circle): area 12.57
shape 1 (rect): area 12.00

=== enumerations ===
COLOR_RED=0 COLOR_GREEN=5 COLOR_BLUE=6 (auto-increment after an explicit value)
c is green; sizeof(Color)=4 (an integer type)
shape kind 0, shape kind 1
permissions rw-: read=1 write=1 exec=0
Note: C does not stop you from assigning 42 to a Color: enums are not type-safe in C.
```

## 10. Common Mistakes

**1. Reading a union member that wasn't written**  
Gives reinterpreted bytes (or a trap representation); track the active member.

**2. No tag field**  
Nobody knows which member is valid.

**3. Assuming enum has a fixed size**  
Implementation-defined integer type (C23 allows fixing it).

**4. Assigning arbitrary ints to enums**  
Legal in C but defeats the purpose; validate input.

**5. Switch on enum without default/handling new values**  
Add a case when you add a constant; use -Wswitch.

## 11. Best Practices

- Use tagged unions, with the tag set whenever the union is written.
- Add a `COUNT` sentinel to enums used as indexes.
- Use `-Wswitch` / `-Wswitch-enum`.
- Use `memcpy` for portable type punning.
- Use unsigned powers of two for flag enums.

## 12. Practice Exercises

### Beginner (5)

1. Print `sizeof` for a union and an equal struct.
   *Hint: Same members.*
2. Store an int in a union and read a char array view.
   *Hint: Show bytes.*
3. Create an `enum` for weekdays and print names with a switch.
   *Hint: Add default.*
4. Make a flags enum and test a bit.
   *Hint: `&`.*
5. Explain why writing `u.f` then reading `u.i` is not portable.
   *Hint: Representations.*

### Intermediate (3)

6. Build a tagged union `Value` (int/double/string) with a `print_value` function.
   *Hint: switch on kind.*
7. Implement a traffic-light state machine with `enum` and `switch`.
   *Hint: Transition table.*
8. Detect endianness with a union and with `memcpy`; compare.
   *Hint: uint32_t.*

### Challenging (2)

9. Implement a tiny expression tree whose nodes are a tagged union (number, add, mul) and evaluate it recursively.
   *Hint: Pointers to children.*
10. Design a bit-flag permission system (`rwx` for user/group/other) with enums and helper functions.
   *Hint: Shifts and masks.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. How is a union laid out?
2. Size of a union?
3. Struct vs union?
4. What is a tagged union?
5. Default value of the first enum constant?
6. Are enums type-safe in C?
7. Can an enum constant be used in a case label?
8. Why use enums over `#define`?
9. Is union type punning allowed?
10. What does typedef add?

### Answers

1. All members share the same starting address.
2. At least the size of its largest member (plus padding).
3. Struct holds all members; union holds one at a time.
4. A union plus a field recording the active member.
5. 0.
6. No, they're integers.
7. Yes, it's an integer constant expression.
8. Scope, grouping, debugger visibility, `-Wswitch` checking.
9. In C (C99 TC3/C11) yes, result is implementation-defined; `memcpy` is the portable idiom.
10. A new name for a type.

## 14. Quick Revision

- Union = shared memory, one active member.
- Tagged union = kind + union.
- Enum constants are ints, numbered from 0 unless set.
- Enums aren't type-safe.
- Use `memcpy` for punning.
- Flags: powers of two with `|`/`&`.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
