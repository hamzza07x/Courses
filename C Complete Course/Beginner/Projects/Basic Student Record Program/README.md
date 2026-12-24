# Basic Student Record Program

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Stores student roll numbers, names and marks; lists, searches by name (case-insensitive) and shows statistics.

## 2. Requirements

- Reject duplicate roll numbers.
- Validate marks 0-100.
- Case-insensitive substring search.
- Show count, average and top student.

## 3. Concepts Demonstrated

- Parallel arrays
- `strstr`, `tolower`
- Validated numeric input with `strtod`
- Statistics loop

## 4. Files

- `main.c`

## 5. Architecture / Design

Arrays `roll[]`, `name[][]`, `marks[]` share an index. Search lower-cases copies of both the stored name and the query before calling `strstr`.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o basic_student_record_program
./basic_student_record_program 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
101
Ada Lovelace
95.5
1
102
Alan Turing
88
1
101
2
3
ada
4
0
```

```text

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Roll number (1-9999): Name: Marks (0-100): Added.

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Roll number (1-9999): Name: Marks (0-100): Added.

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Roll number (1-9999): Duplicate roll number.

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Roll   Name                  Marks
101    Ada Lovelace           95.5
102    Alan Turing            88.0

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Name contains: 101 Ada Lovelace 95.5

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Students: 2  Average: 91.75  Top: Ada Lovelace (95.5)

1 Add  2 List  3 Search by name  4 Statistics  0 Exit
Choice: Bye.
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Empty names, duplicate or out-of-range roll numbers and invalid marks are rejected.

## 9. Possible Improvements

- Use `struct` and `qsort` to sort by marks.
- Edit and delete records.
- Load/save to a CSV file.
- Grade distribution histogram.

