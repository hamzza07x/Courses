# Linked List Implementation

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A reusable singly linked list library (`list.h`/`list.c`) with head and tail pointers and a driver (`main.c`) that checks every operation.

## 2. Requirements

- Push front/back, insert after a node, pop front, remove by value, find.
- Reverse in place and merge sort in O(n log n).
- No leaks: `list_destroy` frees every node.
- Header documents ownership and failure behavior.

## 3. Concepts Demonstrated

- Modular design with a public header
- Pointer manipulation (reverse, merge)
- Self-checking tests with a `CHECK` macro
- Memory ownership

## 4. Files

- `list.c`
- `main.c`
- `list.h`

## 5. Architecture / Design

`List` stores `head`, `tail` and `size`, so `push_back` is O(1). `list_sort` is a top-down merge sort on nodes (no allocation) using a dummy node to avoid head special cases. Every function maintains the invariant that `tail` is the last node (or NULL when empty).

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic list.c main.c -o linked_list_implementation
./linked_list_implementation 
```

## 7. Sample Execution


```text
after push_back x5 and push_front: [size=6] 5 -> 10 -> 20 -> 30 -> 40 -> 50 -> NULL
insert 35 after 30:                [size=7] 5 -> 10 -> 20 -> 30 -> 35 -> 40 -> 50 -> NULL
remove 50 (and 999 not found):     [size=6] 5 -> 10 -> 20 -> 30 -> 35 -> 40 -> NULL
reversed:                          [size=6] 40 -> 35 -> 30 -> 20 -> 10 -> 5 -> NULL
sorted (merge sort):               [size=6] 5 -> 10 -> 20 -> 30 -> 35 -> 40 -> NULL
pop_front returned 5:              [size=5] 10 -> 20 -> 30 -> 35 -> 40 -> NULL
all checks passed; list destroyed.
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Allocation failures return 0; `pop_front` on an empty list returns 0 instead of crashing; the driver aborts with the failing line if any check fails.

## 9. Possible Improvements

- Doubly linked variant with O(1) removal of a known node.
- Generic list using `void *` payloads and a destroy callback.
- Iterator API.
- Unit tests under ASan and Valgrind.

