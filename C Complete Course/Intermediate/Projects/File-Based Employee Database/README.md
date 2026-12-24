# File-Based Employee Database

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Employees are stored as fixed-size binary records, which allows random access: update a salary or mark a record deleted without rewriting the file.

## 2. Requirements

- Fixed 37-byte records addressed by `index * REC_SIZE`.
- Field-by-field serialization (no struct dumping).
- Soft delete using an `active` flag.
- Statistics over active records.

## 3. Concepts Demonstrated

- Binary I/O with `fseek/fread/fwrite` (Module 18)
- Explicit little-endian integer encoding
- Bitwise shifts for serialization (Module 19)
- Soft deletion

## 4. Files

- `main.c`

## 5. Architecture / Design

`write_rec`/`read_rec` convert between the in-memory struct and a byte buffer with an explicit layout: 4-byte little-endian ID, 1-byte active flag, 24-byte name, 8-byte double. This avoids struct padding and endianness problems for the integer field; the double still assumes IEEE-754 and the same byte order on both machines, a documented limitation.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o file-based_employee_database
./file-based_employee_database employees.dat
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
7
Grace Hopper
9500
1
3
Alan Kay
8700.5
1
7
2
3
7
10000
4
3
2
5
0
```

```text

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Employee ID: Name: Salary: Added.

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Employee ID: Name: Salary: Added.

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Employee ID: ID already exists.

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: ID         Name                           Salary
7          Grace Hopper                  9500.00
3          Alan Kay                      8700.50

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: ID: New salary: Updated in place.

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: ID: Deleted (marked inactive).

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: ID         Name                           Salary
7          Grace Hopper                 10000.00

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Active employees: 1, payroll 10000.00, average 10000.00, highest 10000.00; file holds 2 slots of 37 bytes

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Closed.
```

**Second run** with input `2 / 5 / 0` (data loaded from the file saved by the first run):

```text

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: ID         Name                           Salary
7          Grace Hopper                 10000.00

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Active employees: 1, payroll 10000.00, average 10000.00, highest 10000.00; file holds 2 slots of 37 bytes

1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit
Choice: Closed.
```

The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

IDs must be whole numbers in range; duplicates are refused; all file operations check return values; names are truncated safely into 24 bytes.

## 9. Possible Improvements

- Compaction command that rewrites the file without inactive records.
- Index (hash table or sorted array) for O(1)/O(log n) lookup by ID.
- Store salary as integer cents.
- File header with magic number and version.

