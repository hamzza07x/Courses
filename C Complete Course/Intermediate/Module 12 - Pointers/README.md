# Module 12: Pointers

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

A pointer is a variable that stores a memory address. Pointers make dynamic memory, data structures, efficient parameter passing and string handling possible, and they are also the main source of crashes and security bugs in C. Learn them precisely.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare, initialize and dereference pointers.
- Use `&` and `*` correctly and explain memory addresses.
- Perform and reason about pointer arithmetic and comparison.
- Relate pointers to arrays, strings and functions.
- Use pointers to pointers, arrays of pointers, `void *` and `NULL`.
- Distinguish constant pointers from pointers to constant data.
- Recognize, prevent and debug dangling, wild and NULL pointer errors.

## 3. Prerequisites

Modules 08-11 (functions, arrays, strings).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to pointers and memory addresses

Every object lives at a **memory address**. A **pointer** is an object whose value is such an address. Think of memory as numbered boxes: a pointer holds the box number, not the content. Addresses are implementation details: never rely on their numeric values.

### 4.2. Address-of operator (&) and Dereference operator (*)

`&x` yields the address of `x`. `*p` accesses the object `p` points to (reading or writing). In a declaration `int *p;` the `*` is part of the type, in an expression it dereferences.

### 4.3. Pointer declaration and initialization

`int *p = &x;` or `int *p = NULL;`. In `int *a, b;` only `a` is a pointer: write one declaration per line. Always initialize pointers; an uninitialized pointer is a *wild pointer*.

### 4.4. Pointer types

A pointer's type tells the compiler how many bytes to read (`int *` reads `sizeof(int)`) and how far arithmetic moves. Different object pointer types are not interchangeable without a cast, and casting can violate aliasing rules (Module 21).

### 4.5. Pointer arithmetic

`p + n` moves by `n` **elements**, i.e. `n * sizeof *p` bytes. Valid only inside an array (or one past its end). `p - q` gives the element distance as `ptrdiff_t`. `p[i]` is defined as `*(p + i)`. Arithmetic outside the array is undefined behavior.

### 4.6. NULL pointers

`NULL` (or `0`/`nullptr` in C23) is a pointer value guaranteed not to point to any object. Dereferencing it is undefined (usually a crash). Check pointers that may be NULL (e.g. results of `malloc`, `strchr`).

### 4.7. Void pointers

`void *` is the generic object pointer: any object pointer converts to and from it without a cast in C. It cannot be dereferenced or used in arithmetic (a GCC extension allows it; don't use that). `malloc` and `qsort` use it. You must convert back to the original type before use.

### 4.8. Pointer comparison

`==` and `!=` work on any pointers of compatible types. Relational `< >` are meaningful only for pointers into the same array (or one past it).

### 4.9. Pointers and arrays

`a` decays to `&a[0]` in most expressions, so `*(a+i)` equals `a[i]`. But an array is not a pointer: `sizeof a` is the whole array, `&a` has type `int (*)[N]`, and you cannot assign to an array name.

### 4.10. Pointers and strings

A string is a `char` array; `char *` walks it until `'\0'`. `const char *s = "lit";` points to read-only storage. Loops like `while ((*d++ = *s++))` implement copy.

### 4.11. Pointers and functions

Pass pointers to let functions modify objects or avoid copying; return pointers only to objects that outlive the call (heap, static, or caller-provided memory), never to locals.

### 4.12. Pointers to pointers and Array of pointers

`int **pp = &p;` is a pointer to a pointer; used to modify a pointer parameter, for dynamic 2-D arrays and `argv` (`char **`). `const char *words[3]` is an **array of pointers**, each pointing to a string.

### 4.13. Constant pointers and Pointers to constant data

Read declarations right to left. `const int *p`: pointer to constant int (can't change `*p`, can retarget `p`). `int *const p`: constant pointer (can change `*p`, can't retarget). `const int *const p`: neither. Use `const T *` for read-only parameters.

### 4.14. Common pointer errors, Dangling pointers and Wild pointers

**Wild pointer:** never initialized. **Dangling pointer:** points to an object whose lifetime ended (freed memory, returned address of a local). **NULL dereference.** **Out-of-bounds arithmetic.** **Memory leak** (lost pointer). Habits that prevent them: initialize, set to NULL after `free`, never return `&local`, check bounds, use sanitizers (`-fsanitize=address`).

## 5. Syntax and Rules

```c
int x = 5;  int *p = &x;   *p = 6;
int a[3];   int *q = a;    q[1] = *(q + 2);
void *v = p; int *back = v;
const int *r1;   int *const r2 = &x;
int **pp = &p;   const char *names[] = {"a", "b"};
```

## 6. Practical Examples

```c
void to_upper(char *s) { for (; *s; s++) *s = (char)toupper((unsigned char)*s); }
```

## 7. Source Code Explanation

The file [`pointers.c`](pointers.c) is the runnable companion to this README.

`demo_basics` shows `&`, `*`, writes through a pointer and pointer sizes. `demo_arithmetic_arrays` shows scaling, subtraction, iteration and why an array is not a pointer. `demo_strings` walks strings. `demo_functions_and_levels` covers swap, returning a pointer into the caller's array, and `**`. `demo_void_null_pointer_arrays` shows `void *`, NULL checks and an array of pointers. `demo_const` has all three const forms (invalid lines are in comments). `demo_errors` sets a pointer to NULL after `free` and explains each error class without triggering it.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic pointers.c -o pointers
./pointers
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g pointers.c -o pointers
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined pointers.c -o pointers_san
./pointers_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `pointers.exe`; run it as `./pointers.exe` (or `pointers.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== basics ===
value=42 *p=42  (p points to value: yes)
after *p = 99, value=99
sizeof(int)=4 sizeof(int*)=8 sizeof(char*)=8 (pointers have their own size)
an address printed with %p: (non-null, varies per run)

=== arithmetic and arrays ===
*p=10 *(p+1)=20 *(p+4)=50  a[2]==*(a+2): 1
q - p = 4 elements (type ptrdiff_t); p < q: 1
10 20 30 40 50 
sizeof a = 20 but sizeof p = 8: an array is NOT a pointer
pc+1 moves 1 byte, pd+1 moves 8 bytes (scaled by the pointed-to type)

=== pointers and strings ===
length of "pointer" counted with a pointer = 7
pointer copy: copy me

=== pointers and functions, pointer to pointer ===
swap -> a=2 b=1
largest set to 0 -> 3 0 5
pointer to pointer: x=70 *px=70 **ppx=70

=== void*, NULL, array of pointers ===
void* to int: 5
same void* now to double: 2.5
NULL pointer check before use: safe, nothing dereferenced
alpha, beta, gamma
pointer comparison: &words[0] < &words[2] is 1 (valid: same array)

=== const forms ===
*p1=2 *p2=10 *p3=10  (read the declaration right-to-left)

=== common pointer errors (safe demonstration) ===
after free, pointer set to NULL (no dangling pointer)
wild = uninitialized pointer, dangling = pointer to freed/dead object, null deref = crash
```

## 10. Common Mistakes

**1. Dereferencing NULL or an uninitialized pointer**  
Crash or silent corruption. Initialize and check.

**2. Returning the address of a local**  
`int *f(void){int x=1; return &x;}` dangles.

**3. `sizeof` on a pointer parameter**  
It gives pointer size, not array size.

**4. Pointer arithmetic out of range**  
Undefined even without dereferencing.

**5. Modifying string literals**  
`char *s = "abc"; s[0]='x';` is undefined.

## 11. Best Practices

- Initialize every pointer (to an object or `NULL`).
- Set pointers to NULL after `free`.
- Use `const` wherever data is read-only.
- Keep pointer arithmetic inside array bounds.
- One declarator per line.
- Run with `-fsanitize=address,undefined` during development.

## 12. Practice Exercises

### Beginner (5)

1. Swap two ints with pointers.
   *Hint: `*a`, `*b`.*
2. Print an array using pointer arithmetic only.
   *Hint: `for (p=a; p<a+n; p++)`.*
3. Find a character in a string and return a pointer to it.
   *Hint: Return `NULL` if absent.*
4. Write `my_strlen` with a pointer.
   *Hint: Subtract pointers.*
5. Demonstrate the three `const` forms and which lines fail to compile.
   *Hint: Uncomment each.*

### Intermediate (3)

6. Reverse an array in place with two pointers.
   *Hint: `lo++`, `hi--`.*
7. Implement `my_strcpy` and `my_strcmp` using pointers.
   *Hint: Idiom `*d++ = *s++`.*
8. Write a function returning the address of the largest element; use it to modify that element.
   *Hint: Return `int *`.*

### Challenging (2)

9. Allocate a rows x cols matrix as `int **` and as a single block with `int *`; compare memory use and cache behavior.
   *Hint: Free correctly.*
10. Write `void *find(void *base, size_t n, size_t size, const void *key, cmp)` (a generic linear search).
   *Hint: Use `char *` arithmetic.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does a pointer store?
2. `*p` vs `&x`?
3. Why does `p + 1` move by `sizeof *p` bytes?
4. Is an array a pointer?
5. What is a dangling pointer?
6. What is a wild pointer?
7. Why can't you dereference `void *`?
8. Difference between `const int *p` and `int *const p`?
9. What is `p[i]` equal to?
10. When are `<` and `>` on pointers valid?

### Answers

1. A memory address.
2. Dereference vs address-of.
3. Pointer arithmetic is scaled by the pointed-to type.
4. No; it decays to one in most expressions.
5. Pointer to an object whose lifetime ended.
6. An uninitialized pointer.
7. It has no type, so no known size.
8. Pointer to const data vs const pointer.
9. `*(p + i)`.
10. Only for pointers into the same array object.

## 14. Quick Revision

- Pointer = address with a type.
- `&` address-of, `*` dereference.
- Arithmetic scales by element size; stay in bounds.
- Arrays decay; `sizeof` differs.
- `const` read right-to-left.
- Initialize, check NULL, null after free, never return `&local`.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
