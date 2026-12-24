# Student Management System

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Add, list (sorted by marks), update and delete students; data is loaded from and saved to a text file so it survives between runs.

## 2. Requirements

- Dynamic array of `Student` structs that grows with `realloc`.
- Persist to a `id|name|marks` text file.
- Reject duplicate IDs, invalid marks and names containing the `|` separator.
- Sort the listing with `qsort`.

## 3. Concepts Demonstrated

- Structures and dynamic memory (Modules 13-14)
- File I/O with `fopen/fgets/sscanf/fprintf` (Module 18)
- `qsort` callbacks (Module 11)
- Input validation helpers

## 4. Files

- `main.c`

## 5. Architecture / Design

`Roster` holds `items/count/cap`. `load` parses with `sscanf("%d|%31[^|]|%lf")`; unparsable lines are skipped. `save` returns the result of `fclose` so a failed final flush is reported. Deletion swaps with the last element (O(1), order not preserved). Listing sorts a **copy** so storage order is untouched.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o student_management_system
./student_management_system students.txt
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
3
102
91
2
0
```

```text
Loaded 0 student(s) from /tmp/sms_demo.txt

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID (1-99999): Name: Marks (0-100): Added.

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID (1-99999): Name: Marks (0-100): Added.

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID (1-99999): ID already exists.

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID to update: New marks (0-100): Updated.

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID    Name                   Marks
101   Ada Lovelace           95.50
102   Alan Turing            91.00

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: Saved. Bye.
```

**Second run** with input `2 / 4 / 101 / 2 / 0` (data loaded from the file saved by the first run):

```text
Loaded 2 student(s) from /tmp/sms_demo.txt

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID    Name                   Marks
101   Ada Lovelace           95.50
102   Alan Turing            91.00

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID to delete: Deleted.

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: ID    Name                   Marks
102   Alan Turing            91.00

1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit
Choice: Saved. Bye.
```

The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

All numeric input goes through `strtod` with range and trailing-junk checks; allocation and file failures are reported; EOF on stdin exits cleanly.

## 9. Possible Improvements

- Binary index file for fast lookup by ID.
- Search by name and grade statistics.
- Backup file and atomic save (write temp + `rename`).
- Escape the `|` separator instead of rejecting it, or use a real CSV parser.

