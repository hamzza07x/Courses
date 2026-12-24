# Custom Memory Allocator

> **Level:** Advanced | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A teaching implementation of `malloc`/`calloc`/`realloc`/`free` on top of one fixed arena: first-fit search, block splitting, immediate coalescing of neighbors through boundary information, 16-byte alignment, misuse detection (double free, foreign pointers) and a heap consistency checker.

## 2. Requirements

- Manage a caller-supplied arena (no system calls): `alloc_init(arena, size)`.
- `my_malloc`, `my_calloc` (overflow-checked), `my_realloc` (grow in place when the next block is free), `my_free`.
- Every returned pointer is 16-byte aligned.
- Detect double free and invalid pointers without crashing.
- Provide statistics and a consistency checker used by a randomized stress test.

## 3. Concepts Demonstrated

- Heap internals: headers, free lists, splitting, coalescing (Module 21)
- Pointer arithmetic on `unsigned char *` and alignment (Modules 12, 21)
- Defensive programming and invariants (Module 28)
- Fragmentation (Module 13)

## 4. Files

- `allocator.c`
- `main.c`
- `allocator.h`

## 5. Architecture / Design

The arena is a sequence of **blocks that tile it exactly**: `[header][payload][header][payload]...`. A 32-byte header (kept a multiple of 16 so payloads stay 16-byte aligned) stores the block's total `size`, the `prev_size` of its physical neighbor (so the previous block is found in O(1), the *boundary-tag* idea) and a magic value (`USED`/`FREE`) that also catches wild pointers. `my_malloc` walks the blocks first-fit and **splits** a block when the remainder can hold another header plus the minimum payload. `my_free` marks the block free and **coalesces** immediately with a free next and/or previous neighbor, so two free blocks are never adjacent (an invariant the checker verifies). `my_realloc` first tries to absorb a free next block. Allocation is O(number of blocks); real allocators add size-segregated free lists, bins and thread caches to be O(1).

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic allocator.c main.c -o custom_memory_allocator
./custom_memory_allocator 
```

## 7. Sample Execution


```text
fresh arena                        in use:     0 B in  0 block(s) | free blocks: 1, largest free: 65488 B | consistent: yes
alignment of results is 16: yes
after 3 allocations                in use:   624 B in  3 block(s) | free blocks: 1, largest free: 64768 B | consistent: yes
freed middle block (hole)          in use:   416 B in  2 block(s) | free blocks: 2, largest free: 64768 B | consistent: yes
freed first block (coalesces with hole) in use:   304 B in  1 block(s) | free blocks: 2, largest free: 64768 B | consistent: yes
freed last block (all merged)      in use:     0 B in  0 block(s) | free blocks: 1, largest free: 65488 B | consistent: yes
misuse events detected (double free + invalid pointer): 2
calloc zeroed memory: yes; calloc overflow request rejected: yes
realloc preserved contents: yes
after calloc/realloc/free          in use:     0 B in  0 block(s) | free blocks: 1, largest free: 65488 B | consistent: yes
stress test: 10047 allocations ok, 0 refused, corruption/consistency failures: 0
after freeing everything: 1 free block(s), largest free 65488 B of 65520 (full coalescing: yes)
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

`my_free(NULL)` is a no-op. A pointer outside the arena, misaligned, or without a valid magic is rejected and counted. Freeing a block twice is detected by its `FREE` magic. `my_calloc(n, size)` refuses `n * size` overflow. `alloc_check()` validates sizes, back-pointers, tiling and the no-adjacent-free-blocks invariant.

## 9. Possible Improvements

- Segregated free lists or a size-class bitmap for O(1) allocation.
- Best-fit or next-fit policies and a fragmentation comparison (see the OS Components project).
- Thread safety with a lock or per-thread arenas.
- Guard bytes ('red zones') and poisoning of freed memory to catch overflows and use-after-free.
- Growing the arena on demand with `mmap`/`sbrk` (POSIX).

**Limits:** single-threaded, fixed-size arena, first-fit linear scan, no returning memory to the OS. It is an educational allocator, not a replacement for the C library's.