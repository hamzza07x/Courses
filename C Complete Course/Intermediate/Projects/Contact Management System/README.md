# Contact Management System

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

An address book with validated phone numbers and e-mail addresses, sorted listing, search, edit and delete.

## 2. Requirements

- Dynamic array of contacts.
- Validate phone (7-15 digits plus `+ - ( )`) and e-mail (simple structural checks).
- Case-insensitive sorting and searching.
- Persist to a text file.

## 3. Concepts Demonstrated

- Dynamic arrays and `memmove` for deletion
- `<ctype.h>` validation
- Case-insensitive comparison
- `qsort` with a custom comparator

## 4. Files

- `main.c`

## 5. Architecture / Design

`Book` is a growable array of `Contact`. Deleting shifts the tail with `memmove` (preserving order). `valid_email` is deliberately simple: real e-mail validation is a rabbit hole, and the only reliable check is sending a message.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o contact_management_system
./contact_management_system contacts.txt
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
Zoe Adams
+1 555-123-4567
zoe@example.com
1
bob smith
(555) 987-6543
bob@mail.org
1
Bad Phone
abc
2
3
smi
4
Zoe Adams
555-000-1111
5
bob smith
2
0
```

```text
0 contact(s) loaded.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Name: Phone: Email: Contact added.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Name: Phone: Email: Contact added.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Name: Phone: Invalid phone (7-15 digits, may include + - ( ) ).

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: bob smith        (555) 987-6543   bob@mail.org
Zoe Adams        +1 555-123-4567  zoe@example.com

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Search text: bob smith        (555) 987-6543   bob@mail.org

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Name of contact: New phone: Updated.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Name to delete: Deleted.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Zoe Adams        555-000-1111     zoe@example.com

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Saved. Bye.
```

**Second run** with input `2 / 0` (data loaded from the file saved by the first run):

```text
1 contact(s) loaded.

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Zoe Adams        555-000-1111     zoe@example.com

1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit
Choice: Saved. Bye.
```

The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Names must be non-empty and free of `|`; invalid phones/e-mails are rejected with a message; duplicate names are refused.

## 9. Possible Improvements

- Groups/tags and multiple phones per contact.
- Import/export vCard or CSV.
- Binary search after sorting.
- Unicode-aware collation.

