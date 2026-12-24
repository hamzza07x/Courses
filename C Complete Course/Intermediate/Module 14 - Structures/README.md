# Module 14: Structures

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

A structure groups related values of different types into one object, such as a student's name, age and GPA. Structures are the basis of records, linked data structures and nearly every real C API.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare, initialize and access structures.
- Use arrays of structures, nested structures and `typedef`.
- Pass structures to functions by value and by pointer.
- Use the arrow operator with pointers to structures.
- Build a self-referential structure.
- Explain padding and alignment.

## 3. Prerequisites

Modules 08-13 (functions, arrays, strings, pointers, dynamic memory).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to structures and Structure declaration

A `struct` is a user-defined type containing named **members**. `struct Point { int x, y; };` declares a type (no memory yet); `struct Point p;` defines an object. Members are laid out in declaration order.

### 4.2. Structure initialization

`struct Point p = {3, 4};` (positional), `{.y = 9, .x = 1}` (designated, C99; unspecified members become zero), `= {0}` zero-initializes. Structs of the same type can be assigned with `=` (member-wise copy), but cannot be compared with `==`.

### 4.3. Accessing structure members

`obj.member` for objects, `ptr->member` for pointers (`ptr->m` is `(*ptr).m`).

### 4.4. Array of structures

`Student class[30];` stores records contiguously; iterate with an index; sort with `qsort` on a member. Good for small tables.

### 4.5. Nested structures

A struct may contain another struct (`Rect` contains `Point`). Access with chained dots: `r.top_left.x`. A struct cannot contain itself, only a pointer to itself.

### 4.6. Structures and functions

Passing by value copies the whole struct (fine for small ones); returning a struct by value is allowed. For large structs or to modify the caller's object, pass a pointer: `void birthday(Student *s)`; use `const Student *` for read-only access.

### 4.7. Pointers to structures and the arrow operator

`Student *ps = &s; ps->age++;` is the standard access form. Dynamic structs: `Student *p = malloc(sizeof *p);`. Always check for NULL before `->`.

### 4.8. typedef with structures

`typedef struct { ... } Student;` lets you write `Student` instead of `struct Student`. Use a tag when the struct refers to itself (`typedef struct Node {...} Node;`). Do not hide pointers behind typedefs.

### 4.9. Self-referential structures

`struct Node { int value; struct Node *next; };` contains a pointer to its own type. This is the building block of linked lists, trees and graphs (Module 20).

### 4.10. Structure padding and alignment

Compilers insert **padding** bytes so each member is aligned to its natural boundary, so `sizeof` can exceed the sum of members and depends on the ABI. Ordering members from largest to smallest reduces padding. `offsetof(type, member)` from `<stddef.h>` gives a member's byte offset. Never assume layout when reading/writing binary data: serialize member by member (endianness too).

## 5. Syntax and Rules

```c
struct Tag { type a; type b; };           struct Tag t = {1, 2};
typedef struct { char name[20]; int age; } Student;
t.a = 5;      Student *p = &s;   p->age = 21;
typedef struct Node { int v; struct Node *next; } Node;
```

## 6. Practical Examples

```c
Student s = {.name = "Ada", .age = 20};
Student *ps = &s;
printf("%s is %d\n", ps->name, ps->age);
```

## 7. Source Code Explanation

The file [`structures.c`](structures.c) is the runnable companion to this README.

`main` walks through declaration/initialization (including designated init and struct assignment), an array of `Student`, a pointer with `->`, a nested `Rect`, a 3-node linked list built with `malloc` and freed, and a padding comparison using `sizeof` and `offsetof`. `make_student` returns a struct by value; `print_student` takes `const Student *`; `birthday` modifies through a pointer.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic structures.c -o structures
./structures
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g structures.c -o structures
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined structures.c -o structures_san
./structures_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `structures.exe`; run it as `./structures.exe` (or `structures.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== declaration, initialization, access ===
p1=(13,4) p2=(1,9) p3 copy=(13,4)

=== array of structures ===
Ada      age=20 gpa=3.90
Linus    age=22 gpa=3.40
Grace    age=21 gpa=3.80
average gpa = 3.70

=== pointers to structures and -> ===
(*ps).age=23 and ps->age=23 are the same thing (-> is shorthand)

=== nested structures ===
rect at (0,0) size 8x5 area=40

=== self-referential structure (linked list of 3 nodes) ===
1 -> 2 -> 3 -> NULL

=== padding and alignment (implementation-defined) ===
sizeof(struct Padded)=12  sizeof(struct Reordered)=8
offsetof(Padded,a)=0 b=4 c=8 (padding inserted so b is aligned)
Never write a struct to a file or network with fwrite and expect another system to read it: padding and endianness differ.
```

## 10. Common Mistakes

**1. Comparing structs with `==`**  
Not allowed; compare members (or use `memcmp` only if padding is zeroed, which is risky).

**2. Using `.` on a pointer**  
Use `->`.

**3. Array member copy with `=`**  
`s2.name = s1.name` is illegal for arrays; use `strcpy`/`snprintf`. Whole-struct assignment does copy array members.

**4. Assuming `sizeof` is the sum of members**  
Padding.

**5. Writing structs to files with fwrite**  
Not portable (padding, endianness, pointers).

## 11. Best Practices

- Pass large structs by `const` pointer.
- Initialize all members.
- Order members to reduce padding.
- Provide create/destroy functions for structs owning memory.
- Use `typedef` sparingly and consistently.
- Serialize explicitly for files/networks.

## 12. Practice Exercises

### Beginner (5)

1. Define a `Book` struct and print one.
   *Hint: title, author, year.*
2. Read a student's data and print it.
   *Hint: `fgets` for names.*
3. Array of 5 structs: compute average marks.
   *Hint: Loop.*
4. Use `->` to modify a struct inside a function.
   *Hint: Pointer parameter.*
5. Print `sizeof` of a struct and the sum of its members; explain the difference.
   *Hint: Padding.*

### Intermediate (3)

6. Sort an array of students by GPA with `qsort`.
   *Hint: Comparator on `->gpa` via casts.*
7. Nested struct `Date` inside `Person`; compute age.
   *Hint: Chained dots.*
8. Create a dynamic array of structs that grows with `realloc`.
   *Hint: Module 13 pattern.*

### Challenging (2)

9. Build a linked list of structs with insert-sorted and delete-by-key.
   *Hint: Pointer to pointer trick.*
10. Reorder a struct's members to minimize size and verify with `offsetof`.
   *Hint: Largest alignment first.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Difference between struct declaration and definition?
2. Dot vs arrow?
3. Can structs be assigned and compared?
4. Why can't a struct contain itself?
5. What is padding?
6. How to reduce padding?
7. What does `offsetof` give?
8. Pass struct by value or pointer?
9. What does typedef do for structs?
10. Can you `fwrite` a struct portably?

### Answers

1. Declaration creates a type; definition creates an object.
2. `.` on objects, `->` on pointers.
3. Assigned yes, compared with `==` no.
4. Infinite size; use a pointer.
5. Bytes inserted for alignment.
6. Order members by decreasing alignment.
7. Byte offset of a member.
8. Small: value; large/modify: pointer.
9. Creates an alias so `struct` isn't needed in declarations.
10. No; layout and endianness vary.

## 14. Quick Revision

- `struct` groups members; `.` vs `->`.
- Assignment copies; `==` is illegal.
- Pass pointers for big structs.
- Self-reference needs a pointer.
- Padding affects `sizeof`; use `offsetof`.
- Serialize explicitly.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
