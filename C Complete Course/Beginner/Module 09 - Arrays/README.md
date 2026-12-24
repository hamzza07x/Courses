# Module 09: Arrays

> **Level:** Beginner | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

An array stores many values of the same type in contiguous memory. Arrays are the foundation for strings, matrices and nearly every data structure, and also a major source of out-of-bounds bugs.

## 2. Learning Objectives

By the end of this module you will be able to:

- Declare, initialize and access one- and multi-dimensional arrays.
- Traverse and print arrays; compute sum, min, max.
- Implement linear search, binary search and bubble sort.
- Pass arrays to functions together with their size.
- Avoid out-of-bounds access.

## 3. Prerequisites

Modules 03-08.

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to arrays

An **array** is a fixed-size sequence of elements of one type stored contiguously. `int a[5];` reserves 5 ints. The size must be known at declaration (C99 also has variable-length arrays; they are optional in C11+ and best avoided).

### 4.2. One-dimensional arrays: array declaration and initialization

`int a[5] = {1,2,3};` initializes the first three and zero-fills the rest; `int b[] = {1,2,3};` deduces size 3; `{0}` zero-fills; C99 designated initializers `{[2]=7}` set specific elements. Local arrays without an initializer contain garbage.

### 4.3. Accessing array elements

`a[i]` with indexes **0 to n-1**. C does **not** check bounds: `a[5]` for a 5-element array is undefined behavior (it may silently corrupt other data).

### 4.4. Traversing arrays and array input and output

Use a `for` loop with index `0 <= i < n`. Use `size_t` for indexes and `sizeof a / sizeof a[0]` for the element count (only where `a` is a real array). Read elements with `scanf("%d", &a[i])` and check the result.

### 4.5. Array operations

Typical operations: sum/average, copy (element by element or `memcpy`; arrays cannot be assigned with `=`), reverse, insert/delete by shifting elements, and counting occurrences.

### 4.6. Finding minimum and maximum

Initialize min and max with the first element (not 0), then compare the rest in one pass: O(n).

### 4.7. Searching in arrays

**Linear search** checks each element: O(n), works on any array. **Binary search** halves a *sorted* range each step: O(log n). Compute the midpoint as `lo + (hi - lo)/2` to avoid overflow.

### 4.8. Basic sorting

**Bubble sort** repeatedly swaps adjacent out-of-order elements: O(n^2), simple, stable. Selection sort and insertion sort are other O(n^2) basics. Real programs use `qsort` or better algorithms (Module 23).

### 4.9. Two-dimensional arrays and multidimensional arrays

`int m[2][3];` is 2 rows of 3 ints stored **row-major** (all of row 0, then row 1). Access `m[r][c]`. Initialize with nested braces. Higher dimensions work the same way (`int cube[2][2][2]`). When passing to a function, all dimensions except the first must be given: `void f(int m[][3], int rows)`.

### 4.10. Arrays and functions

Passing an array passes the address of its first element (the array **decays** to a pointer), so the function can modify the caller's array and `sizeof` inside the function gives the pointer size. Always pass the length: `void f(const int a[], size_t n)`. Use `const` when the function only reads.

## 5. Syntax and Rules

```c
int a[5];                    int b[3] = {1,2,3};
int c[] = {4,5,6};           int d[5] = {[1] = 9};
a[0] = 10;                   int m[2][3] = {{1,2,3},{4,5,6}};
void print(const int a[], size_t n);
```

## 6. Practical Examples

```c
int sum = 0;
for (size_t i = 0; i < n; i++) sum += a[i];
double avg = (double)sum / n;
```

## 7. Source Code Explanation

The file [`arrays.c`](arrays.c) is the runnable companion to this README.

Helpers `print_array`, `find_min_max` (returns two values via pointers), `linear_search`, `binary_search` and `bubble_sort` work on any array. `demo_basics` covers initialization forms, `demo_2d` shows a matrix, transpose and a 3-D array. `main` runs min/max, sum/average, both searches (binary only after sorting) and a reversed copy.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic arrays.c -o arrays
./arrays
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g arrays.c -o arrays
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined arrays.c -o arrays_san
./arrays_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `arrays.exe`; run it as `./arrays.exe` (or `arrays.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
a: 10 20 30 0 0
b has 4 elements (sizeof b / sizeof b[0])
c: 0 0 0 0 0 0 0 0
d: 0 0 7 0 9
after a[1]=99, a[1]=99, last element a[4]=0

data: 42 7 19 3 88 25 61 14
min=3 max=88
sum=259 average=32.38
linear_search(19)=2 linear_search(100)=-1
sorted: 3 7 14 19 25 42 61 88
binary_search(61)=6 binary_search(5)=-1
reversed copy: 88 61 42 25 19 14 7 3

matrix 2x3:
  1  2  3
  4  5  6
transpose 3x2:
  1  4
  2  5
  3  6
cube[1][0][1] = 6, total elements = 8
```

## 10. Common Mistakes

**1. Index out of bounds**  
`a[n]` is one past the end. Valid indexes are 0..n-1.

**2. Using `sizeof` on a parameter**  
Inside a function the array is a pointer, so `sizeof` gives the pointer size.

**3. Assigning arrays**  
`b = a;` is illegal. Copy with a loop or `memcpy`.

**4. Binary search on unsorted data**  
Gives wrong answers.

**5. Uninitialized local arrays**  
They hold garbage; initialize with `= {0}`.

## 11. Best Practices

- Pass array length with the array.
- Use `size_t` and `sizeof a / sizeof a[0]`.
- Mark read-only array parameters `const`.
- Initialize arrays.
- Prefer fixed-size arrays or malloc to VLAs.

## 12. Practice Exercises

### Beginner (5)

1. Read 5 numbers and print them in reverse.
   *Hint: Index from n-1 down.*
2. Find the sum and average of an array.
   *Hint: Use `double`.*
3. Find the second largest element.
   *Hint: Track two values.*
4. Count even and odd numbers.
   *Hint: `%2`.*
5. Copy one array into another.
   *Hint: Loop.*

### Intermediate (3)

6. Remove duplicates from a sorted array in place.
   *Hint: Two indexes.*
7. Rotate an array left by k positions.
   *Hint: Reverse three times.*
8. Add two matrices and multiply two 3x3 matrices.
   *Hint: Triple loop.*

### Challenging (2)

9. Implement insertion sort and compare comparisons/swaps with bubble sort on 1000 random numbers.
   *Hint: Count operations.*
10. Find the longest run of equal elements and the two numbers whose sum equals a target (two-pointer on sorted array).
   *Hint: Sort first.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Index of the first element?
2. What happens on a[n]?
3. Are arrays bounds-checked?
4. How is a 2-D array stored?
5. Can you assign one array to another with `=`?
6. What does an array decay to when passed to a function?
7. Why pass the size separately?
8. Complexity of linear/binary search?
9. What does `int a[5] = {1}` contain?
10. Why `lo + (hi-lo)/2`?

### Answers

1. 0.
2. Undefined behavior.
3. No.
4. Row-major, contiguously.
5. No.
6. A pointer to its first element.
7. The callee cannot recover the length from the pointer.
8. O(n) and O(log n).
9. 1,0,0,0,0.
10. Avoids overflow of `lo+hi`.

## 14. Quick Revision

- Indexes 0..n-1, no bounds checking.
- Arrays are contiguous and row-major.
- Arrays decay to pointers in calls: pass the length.
- Binary search needs sorted data.
- Bubble sort is O(n^2).
- Initialize: `= {0}`.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
