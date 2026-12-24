# Multiplication Table Generator

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Prints the multiplication table of any number up to a chosen multiplier and optionally a formatted N x N grid.

## 2. Requirements

- Accept a base number and a limit.
- Align the output.
- Offer an optional grid (max 12).
- Validate all numbers.

## 3. Concepts Demonstrated

- `for` and nested `for` loops
- Width specifiers like `%4d`
- Reusable validated input function

## 4. Files

- `main.c`

## 5. Architecture / Design

A single `ask` helper validates ranges. The grid prints a header row, a separator and then each row with fixed-width columns.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o multiplication_table_generator
./multiplication_table_generator 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
7
5
6
```

```text
Table of which number (-1000..1000)? Up to which multiplier (1..100)? 
Table of 7
7 x  1 = 7
7 x  2 = 14
7 x  3 = 21
7 x  4 = 28
7 x  5 = 35

Print a full grid 1..N (0 to skip, max 12)? 
    |   1   2   3   4   5   6
----+------------------------
  1 |   1   2   3   4   5   6
  2 |   2   4   6   8  10  12
  3 |   3   6   9  12  15  18
  4 |   4   8  12  16  20  24
  5 |   5  10  15  20  25  30
  6 |   6  12  18  24  30  36
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Every number is range-checked; invalid input re-prompts up to five times.

## 9. Possible Improvements

- Write the table to a text file.
- Print several tables side by side.
- Accept ranges like `2-9`.
- Generate a division table.

