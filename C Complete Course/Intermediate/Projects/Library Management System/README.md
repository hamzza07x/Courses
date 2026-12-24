# Library Management System

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A small library catalog: add books, search by title/author (case-insensitive), issue to a member, return, and persist everything to a file.

## 2. Requirements

- Books with ID, title, author, issued flag and member name.
- Case-insensitive substring search.
- Prevent issuing an already issued book and returning a book that is not issued.
- Save/load a pipe-delimited text file.

## 3. Concepts Demonstrated

- Array of structs and linear search
- String processing (`tolower`, substring match)
- State changes with validation
- File persistence

## 4. Files

- `main.c`

## 5. Architecture / Design

`Book books[MAX_BOOKS]`. `contains_nocase` implements substring search without non-standard functions. `issue`/`return_book` enforce the state machine available -> issued -> available.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o library_management_system
./library_management_system library.txt
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
1
The C Programming Language
Kernighan and Ritchie
1
2
Expert C Programming
Peter van der Linden
4
1
Sara
4
1
3
c programming
2
5
1
5
1
0
```

```text
Library opened: 0 book(s) loaded.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: Title: Author: Book added.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: Title: Author: Book added.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: Member name: Issued.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: Already issued to Sara.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Search title/author: #1    The C Programming Language   Kernighan and Ritchie ISSUED to Sara
#2    Expert C Programming         Peter van der Linden available

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: #1    The C Programming Language   Kernighan and Ritchie ISSUED to Sara
#2    Expert C Programming         Peter van der Linden available

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: Returned.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Book ID: That book is not currently issued.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Saved. Bye.
```

**Second run** with input `2 / 0` (data loaded from the file saved by the first run):

```text
Library opened: 2 book(s) loaded.

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: #1    The C Programming Language   Kernighan and Ritchie available
#2    Expert C Programming         Peter van der Linden available

1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit
Choice: Saved. Bye.
```

The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

IDs are range-checked and unique; fields cannot contain `|`; every lookup handles 'not found'.

## 9. Possible Improvements

- Due dates and fines using `<time.h>`.
- Member records (own struct) and borrowing limits.
- Dynamic array instead of a fixed `MAX_BOOKS`.
- Search index (hash table, Module 20).

