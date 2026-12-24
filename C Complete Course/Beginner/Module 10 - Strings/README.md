# Module 10: Strings

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

C has no string type. A **string** is an array of `char` ending with the null terminator `'\0'`. Almost every C security bug history involves strings, so correct handling is a core skill.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare and initialize strings and explain the null terminator.
- Read and print strings safely.
- Traverse and manipulate strings manually.
- Use `strlen`, `strcpy`, `strcat`, `strcmp`, `strchr` and `strstr` safely.
- Work with arrays of strings.
- Recognize and avoid common string errors.

## 3. Prerequisites

Modules 03-09 (types, loops, arrays, functions).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to strings, character arrays, string declaration and initialization

A string is a `char` array whose last meaningful element is `'\0'`. `char s[] = "Hello";` creates a 6-byte array (5 letters + terminator) you may modify. `char s[10] = "Hi";` fills the rest with `'\0'`. `const char *p = "Hello";` points to a **string literal**, which must not be modified (undefined behavior).

### 4.2. Null terminator

The `'\0'` byte (value 0) marks the end. All string functions rely on it; if it is missing they read past the array. `strlen` counts characters **before** it, while `sizeof` counts the whole array including it.

### 4.3. Reading and printing strings, and string input limitations

Print with `printf("%s", s)` or `puts(s)`. `scanf("%s")` stops at whitespace and is unbounded unless you give a width (`%31s`). `fgets(buf, sizeof buf, stdin)` reads a whole line, bounded, keeping the newline: remove it with `buf[strcspn(buf, "\n")] = '\0'`. Never use `gets`.

### 4.4. String traversal

Loop until the terminator: `for (size_t i = 0; s[i] != '\0'; i++)`. Cast to `unsigned char` before calling `<ctype.h>` functions (`isalpha((unsigned char)c)`).

### 4.5. String manipulation

Reverse, change case, count characters, palindrome test, remove spaces, tokenize. Remember to keep the terminator in place when you build strings by hand.

### 4.6. strlen()

`size_t strlen(const char *s)`: number of characters before `'\0'`, O(n) each call (don't call it in a loop condition on large strings).

### 4.7. strcpy()

`char *strcpy(char *dest, const char *src)` copies including the terminator and **does not check the destination size**. Verify the size first, or use `snprintf`/`memcpy` with explicit lengths. `strncpy` is NOT a safe strcpy (it may leave the result unterminated).

### 4.8. strcat()

`strcat(dest, src)` appends `src` to the end of `dest`; again no bounds check. The destination must already hold a valid string and have room for both plus the terminator.

### 4.9. strcmp()

`int strcmp(const char *a, const char *b)` returns <0, 0 or >0 depending on lexicographic order. **Never compare strings with `==`**: that compares addresses.

### 4.10. strchr() and strstr()

`strchr(s, c)` returns a pointer to the first occurrence of character `c` or `NULL`; `strstr(hay, needle)` finds a substring or returns `NULL`. Subtract the base pointer to get an index (`p - s`, type `ptrdiff_t`, print with `%td`).

### 4.11. String arrays

`const char *days[] = {"Mon","Tue"};` is an array of pointers to literals (cannot modify the text). `char names[3][12]` is a 2-D array of modifiable storage with fixed width. Iterate with `sizeof days / sizeof days[0]`.

### 4.12. Common string-handling errors

Forgetting room for `'\0'`; overflowing a buffer with `strcpy`/`strcat`/`scanf("%s")`; modifying a string literal; comparing with `==`; using `strncpy` as if it terminated; leaving the newline from `fgets`; passing a non-terminated array to `strlen`.

## 5. Syntax and Rules

```c
char a[] = "text";            const char *p = "literal";
size_t n = strlen(a);         if (strcmp(a, "text") == 0) { ... }
snprintf(buf, sizeof buf, "%s-%d", name, id);
```
Header: `<string.h>` (functions), `<ctype.h>` (character classes).

## 6. Practical Examples

```c
char buf[16];
if (fgets(buf, sizeof buf, stdin)) {
    buf[strcspn(buf, "\n")] = '\0';
    printf("Hello, %s!\n", buf);
}
```

## 7. Source Code Explanation

The file [`strings.c`](strings.c) is the runnable companion to this README.

`demo_declaration` shows `sizeof` vs `strlen` and the terminator value. `demo_input` reads a line with `fgets`, strips the newline and counts character classes. `demo_library` uses `strcpy`/`strcat` only after checking the size, then `snprintf`, `strcmp`, `strchr`, `strstr`. `demo_manipulation` reverses a string, upper-cases and tests a palindrome. `demo_string_arrays` contrasts pointer arrays with 2-D char arrays.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic strings.c -o strings
./strings
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g strings.c -o strings
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined strings.c -o strings_san
./strings_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `strings.exe`; run it as `./strings.exe` (or `strings.exe` in cmd.exe).

This program reads from standard input. The output below was produced with this input:

```text
Hello World 2026 ABC
```

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== declaration ===
a="Hello" sizeof=6 strlen=5
b="Hi" sizeof=10 strlen=2
c="C" lit="literal" (strlen=7)
the terminator '\0' has value 0 and is NOT counted by strlen

=== reading (fgets) ===
read: "Hello World 2026 ABC" (20 chars). scanf("%s") would stop at the first space.
upper=5 lower=8 digits=4 spaces=3

=== library functions (bounded use) ===
strcpy+strcat -> "Hello, World"
snprintf wrote "id-42" (needed 5 chars)
strcmp(apple,banana)=<0, strcmp(pear,pear)=0, strcmp(b,a)=>0
strchr first 'n' at index 2
strstr found "needle" at index 9, rest: "needle in the haystack"
strstr missing word returns NULL

=== manipulation ===
reversed 'stressed' -> desserts
upper: [  C PROGRAMMING  ]
"racecar" palindrome? yes

=== arrays of strings ===
Mon Tue Wed 
Eda, Grace, Linus
lookup[2] = two
```

## 10. Common Mistakes

**1. Buffer too small**  
`char s[5] = "Hello";` has no room for the terminator.

**2. `if (s == "yes")`**  
Compares addresses. Use `strcmp(s, "yes") == 0`.

**3. Modifying a literal**  
`char *p = "abc"; p[0] = 'X';` is undefined behavior. Use `char p[] = "abc";`.

**4. Unbounded `scanf("%s")`**  
Buffer overflow.

**5. Trusting `strncpy`**  
It doesn't always terminate; always set the last byte yourself or use `snprintf`.

## 11. Best Practices

- Always reserve space for `'\0'`.
- Prefer `fgets` and `snprintf`.
- Use `const char *` for read-only strings.
- Compare with `strcmp`.
- Track buffer sizes explicitly and check before copying.
- Cast to `unsigned char` for ctype functions.

## 12. Practice Exercises

### Beginner (5)

1. Count vowels and consonants in a string.
   *Hint: `tolower`.*
2. Reverse a string in place.
   *Hint: Two indexes.*
3. Compare two strings without `strcmp`.
   *Hint: Loop until difference.*
4. Convert a string to upper case.
   *Hint: `toupper`.*
5. Count words in a sentence.
   *Hint: Transitions space -> letter.*

### Intermediate (3)

6. Write `my_strlen`, `my_strcpy` (with size), `my_strcat`.
   *Hint: Return an error if too small.*
7. Check if two strings are anagrams.
   *Hint: Letter frequency array of 26.*
8. Remove all spaces from a string in place.
   *Hint: Read/write indexes.*

### Challenging (2)

9. Write a tokenizer that splits a line into words without `strtok` (and then compare with `strtok_r` on POSIX).
   *Hint: Return array of pointers.*
10. Implement a safe `str_append(char *dst, size_t cap, const char *src)` returning an error on truncation.
   *Hint: Use `strlen` and `memcpy`.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is a C string?
2. `sizeof` vs `strlen` for `char s[]="abc"`?
3. Why not use `==` on strings?
4. Why is `gets` dangerous?
5. Can you modify a string literal?
6. Difference between `char *s` and `char s[]` for literals?
7. Is `strncpy` safe?
8. What does `strchr` return when not found?
9. What does `fgets` do with newline?
10. How do you safely format into a buffer?

### Answers

1. A null-terminated array of char.
2. 4 vs 3.
3. It compares pointers.
4. No length limit.
5. No, undefined behavior.
6. Pointer to read-only literal vs a modifiable array copy.
7. Not automatically: it may not null-terminate and pads with zeros.
8. `NULL`.
9. Keeps it if it fits.
10. `snprintf` with the buffer size.

## 14. Quick Revision

- String = char array + `'\0'`.
- `strlen` excludes the terminator, `sizeof` includes it.
- Compare with `strcmp`.
- Bound every copy.
- Literals are read-only.
- `fgets` + `strcspn` to read a line.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
