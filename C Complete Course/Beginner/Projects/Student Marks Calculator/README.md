# Student Marks Calculator

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Reads marks for up to 10 subjects and prints total, percentage, highest, lowest, grade and pass/fail.

## 2. Requirements

- Validate the subject count (1-10) and every mark (0-100).
- Compute total and percentage.
- Assign grades A-F.
- Report highest and lowest marks.

## 3. Concepts Demonstrated

- Arrays-free accumulation and min/max tracking
- Reusable input helper with retries
- `snprintf` to build prompts
- Functions and `if` ladders

## 4. Files

- `main.c`

## 5. Architecture / Design

`read_int_in_range` repeats the prompt up to five times and then gives up, so a broken input stream cannot trap the program. Marks are stored in an array and the total/high/low are tracked while reading.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o student_marks_calculator
./student_marks_calculator 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
4
85
92
78
abc
101
67
```

```text
Number of subjects (1-10): Marks for subject 1 (0-100): Marks for subject 2 (0-100): Marks for subject 3 (0-100): Marks for subject 4 (0-100):   Enter a whole number from 0 to 100.
Marks for subject 4 (0-100):   Enter a whole number from 0 to 100.
Marks for subject 4 (0-100): 
--- Result ---
Total: 322 / 400
Percentage: 80.50%
Highest: 92  Lowest: 67
Grade: B (PASS)
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Non-numeric values and out-of-range marks (the sample enters `abc` and `101`) re-prompt. After five failures the program exits with status 1.

## 9. Possible Improvements

- Subject names and weights (credit hours).
- Compute GPA.
- Process several students and rank them.
- Save a report card to a file.

