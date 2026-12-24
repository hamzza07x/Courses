# Custom Data Structure Library

> **Level:** Advanced | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

`libds`: a reusable library with six containers: dynamic array (`Vec`), doubly linked list (`List`), string-keyed hash map (`Map`), binary heap (`Heap`), ring buffer (`Ring`) and string builder (`StrBuf`), plus a 8,700-check self-test.

## 2. Requirements

- Clear ownership rules per container (which ones copy elements and which hold caller-owned pointers).
- Every function reports failure (allocation failure, bad index) instead of crashing.
- Hash map with open addressing, tombstones and automatic resizing.
- Overflow-safe size arithmetic; no leaks (verified with AddressSanitizer).
- A header documenting the whole API and a `Makefile` that builds `libds.a` and runs the tests.

## 3. Concepts Demonstrated

- Modular design with `ds.h`/`ds.c` and a static library (Modules 11, 29)
- Generic containers with `void *`, `memcpy` and element sizes (Module 21)
- Callbacks: comparators and destructors (Modules 11, 21)
- Dynamic memory with the safe `realloc` pattern (Module 13)
- Hash tables, heaps, circular buffers (Modules 20, 23)
- Testing with a `CHECK` macro (Module 28)

## 4. Files

- `ds.c`
- `main.c`
- `ds.h`
- `Makefile`

## 5. Architecture / Design

`Vec` stores raw bytes (`elem_size` per element) and grows by doubling; capacity arithmetic is checked against `SIZE_MAX`. `List` nodes hold caller-owned `void *` items and an optional `destroy` callback invoked on removal. `Map` uses **linear probing** over a power-of-two table (index = hash & (cap-1)) with FNV-1a hashing, tombstones for deletions and a resize when `len + tombstones` exceeds 70% of capacity (rehashing also clears tombstones). `Heap` is an array-based binary heap parameterized by a comparator. `Ring` is a fixed-capacity circular queue of copied elements. `StrBuf` formats with a two-pass `vsnprintf` (size first, then write). The `DS_PRINTF` macro applies GCC's format-checking attribute only where supported.

## 6. Build and Run

```bash
make          # builds libds.a and ds_test (or: gcc -std=c17 -Wall -Wextra -Wpedantic ds.c main.c -o custom_data_structure_library)
make test
./custom_data_structure_library   # when built with the gcc line
```

## 7. Sample Execution


```text
ds library self-test
Vec: ok
List: ok
Map: ok
Heap/Ring/StrBuf: ok
8738 checks, 0 failure(s)
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Constructors validate arguments (`elem_size == 0`, `capacity == 0`, multiplication overflow); `vec_at` returns NULL out of range; `map_put` copies the key and destroys a replaced value exactly once; the test counts destructor calls (8001 expected) to prove no value is leaked or destroyed twice; all 8,738 checks pass under ASan and UBSan.

## 9. Possible Improvements

- Iterators and `foreach` helpers; `vec_shrink_to_fit`, `map_iter`.
- Robin Hood hashing or SipHash to resist hash-flooding attacks.
- Generic type-safe wrappers using macros or `_Generic`.
- Custom allocator hooks (use the Custom Memory Allocator project).
- Thread-safe variants and a lock-free ring buffer using C11 atomics.

**Limits:** not thread-safe; keys are NUL-terminated strings only; `Map` values are caller-owned unless a destroy callback is provided.