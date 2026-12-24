# Module 30: Secure C Programming

> **Level:** Advanced | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Most serious vulnerabilities in C programs are memory-safety and input-handling bugs: buffer overflows, integer overflows that lead to them, format strings, use-after-free and double free. This module teaches you to **recognize** each class, to **detect** it (sanitizers, static analysis), and above all to **write code that cannot have it** (bounded operations, checked arithmetic, validation, clear ownership). The folder has `secure_c_programming.c` (safe patterns) and `vulnerable_examples.c` (deliberately vulnerable programs to study under AddressSanitizer: no exploit payloads are included). Use these only on your own machine for learning.

## 2. Learning Objectives

By the end of this module you will be able to:

- Explain each vulnerability class and its CWE number.
- Recognize vulnerable code (unbounded copies, unchecked sizes, `printf(user_input)`).
- Detect memory errors with ASan/UBSan and warnings.
- Write secure string handling, checked allocation arithmetic and strict input validation.
- Apply secure coding standards (SEI CERT C) and OS/compiler mitigations.

## 3. Prerequisites

Modules 10-14, 21-22 and 28 (strings, pointers, memory, undefined behavior, sanitizers).

## 4. Detailed Conceptual Explanation

### 4.1. Buffer overflows

A **buffer overflow** writes (or reads) beyond a buffer's end. C does no bounds checking, so the data lands on adjacent memory: other variables, saved registers, allocator metadata. Consequences: crashes, data corruption, information disclosure, and, in the worst case, attacker-controlled code execution. Root causes: unbounded `strcpy/strcat/sprintf/gets`, `scanf("%s")`, trusting a length from input, off-by-one errors, and wrong `sizeof` (`sizeof(ptr)`). CWE-120 (buffer copy without checking size), CWE-787 (out-of-bounds write), CWE-125 (out-of-bounds read), CERT STR31-C, ARR30-C.

### 4.2. Stack-based buffer overflow

The buffer is an **automatic (stack) variable**. The stack frame also holds saved registers and the **return address**; a long enough overwrite can change them. Classic example: `char name[16]; strcpy(name, argv[1]);`. Defences: bounded copies; **stack canaries** (`-fstack-protector-strong`) detect overwrite before return; **NX/DEP** (non-executable stack); **ASLR** (randomized addresses); `_FORTIFY_SOURCE`; shadow stacks/CFI. These raise the cost of exploitation but do not remove the bug. CWE-121. Study it harmlessly: `./vuln stack-overflow` under ASan shows the exact overflowing line.

### 4.3. Heap-based buffer overflow

The buffer is on the **heap** (`malloc`). Overflow corrupts neighbouring chunks and allocator metadata, which can turn later `free`/`malloc` calls into controlled writes. Often caused by a size computed one way and used another (`malloc(n)` then `memcpy(..., n+1)`, or a length field from the network). Defences: always tie copy length to the allocation, ASan during testing, hardened allocators (safe unlinking, tcache checks), `MALLOC_CHECK_`/`GLIBC_TUNABLES`. CWE-122.

### 4.4. Integer overflow vulnerabilities

Arithmetic that wraps (unsigned) or is undefined (signed) produces too-small sizes or negative indexes. Typical chain: `size = count * sizeof(T)` wraps to a small value, `malloc(size)` succeeds, then a loop writes `count` elements into the tiny block (heap overflow). Also: signed/unsigned comparison bugs, truncation when storing a `size_t` in an `int`, `abs(INT_MIN)`. Fix: validate before arithmetic (`a > SIZE_MAX / b`), use `calloc(count, size)` (checks the multiplication), GCC/Clang `__builtin_mul_overflow`, C23 `ckd_mul`. CWE-190, CWE-680, CERT INT30-C, INT32-C, MEM35-C.

### 4.5. Format string vulnerabilities

`printf(user_input)` lets the attacker supply conversion specifiers: `%x`/`%p` leak stack contents, `%s` reads arbitrary addresses (crash), and `%n` **writes** the count of characters printed to a pointer taken from the stack. The fix is trivial: **never** pass untrusted data as the format; write `printf("%s", s)` / `fputs(s, stdout)`. Enable `-Wformat -Wformat-security -Wformat=2`. Applies to `fprintf`, `sprintf`, `snprintf`, `syslog`, `err`, and your own printf-like functions (mark them with `__attribute__((format(printf, ...)))`). CWE-134, CERT FIO30-C.

### 4.6. Memory corruption

The umbrella term for unintended modification of memory: overflows, use-after-free, double free, uninitialized pointers, out-of-bounds indexes, type confusion, races on shared data. Corruption may crash immediately or silently change program behavior later, far from the bug. Defences: memory-safe subsets and idioms (bounds-checked wrappers, ownership rules), sanitizers in testing, fuzzing, static analysis, hardening flags, privilege separation, and, for new components, considering memory-safe languages.

### 4.7. Use-after-free vulnerabilities

Using memory after `free`. The block may be reallocated for something else, so writes through the stale pointer corrupt another object and reads leak its data; attackers can shape the heap so the stale pointer controls a function pointer or length. Fix: **set pointers to NULL after free** (`SAFE_FREE`), single clear owner, no aliases that outlive the owner, avoid returning pointers to freed/stack memory, use arenas for grouped lifetimes. Detect: ASan (`heap-use-after-free`), Valgrind. CWE-416, CERT MEM30-C.

### 4.8. Double-free vulnerabilities

Calling `free` twice on the same pointer corrupts allocator free lists and can give an attacker controlled allocations. Often arises on error paths where two cleanup routines both free a resource. Fix: one owner, `SAFE_FREE` (free + NULL; `free(NULL)` is safe), a single cleanup label (`goto cleanup`) per function, `-fsanitize=address`. CWE-415, CERT MEM31-C.

### 4.9. Improper input validation

Everything from outside the program (arguments, environment, files, network, user input, IPC, even other modules) is **untrusted**. Validate **length, range, type, format and meaning** before use; prefer **allow-lists** to deny-lists; canonicalize before checking (path traversal `../`); reject rather than 'fix'; check numeric parsing with `strtol` and `errno`; limit sizes and counts (denial of service); don't trust length fields (Heartbleed was a missing bounds check). Related: path traversal CWE-22, command injection CWE-78 (`system()` with user text), TOCTOU CWE-367. CWE-20, CERT ERR33-C.

### 4.10. Secure string handling

Rules: always know the destination size and pass it; ensure **termination**; detect truncation; avoid `gets`, `strcpy`, `strcat`, `sprintf`, `scanf("%s")`, and treat `strncpy` as dangerous (not null-terminated, pads with zeros). Prefer `snprintf` (check its return value against the buffer size), `memcpy` after explicit length checks, `fgets`, `strnlen`-style bounded helpers, or a counted-string type (pointer + length). `strlcpy/strlcat` exist on BSD/macOS and glibc 2.38+ but are **not part of ISO C** (C23 did not adopt them); C11 Annex K (`strcpy_s`) is optional and rarely implemented. Use `size_t` for lengths. CERT STR31-C, STR32-C.

### 4.11. Safe memory management

Check every allocation (`NULL`); size with `sizeof *p`; use `calloc` for arrays (overflow-checked, zeroed); free exactly once and null the pointer; define **ownership** for every pointer parameter and return value; avoid returning pointers to locals; initialize all variables; zero secrets before freeing (`explicit_bzero` (glibc/BSD) / `memset_explicit` (C23), because a plain `memset` before `free` may be optimized away); keep lifetimes simple (arenas, RAII-like create/destroy pairs); run ASan/UBSan/Valgrind in CI.

### 4.12. Defensive coding

Design so mistakes fail safely: validate at trust boundaries, check all return values, use enums/status codes, minimize attack surface and privileges (drop privileges, `chroot`/namespaces, `seccomp`), prefer constants and immutability (`const`), bound all loops and recursion, fail closed, avoid `system()`/`popen()` with untrusted text (use `execve` with an argument array), use constant-time comparison for secrets (`constant_time_equal`), and log without leaking secrets.

### 4.13. Secure coding standards

Adopt a written standard and enforce it automatically. **SEI CERT C Coding Standard** (rules and recommendations by topic: PRE, DCL, EXP, INT, FLP, ARR, STR, MEM, FIO, ENV, SIG, ERR, API, CON, MSC, POS); **MISRA C** (safety-critical); **ISO/IEC TS 17961** (analyzable rules); **CWE Top 25** as a risk list; compiler hardening guides (OpenSSF 'Compiler Options Hardening Guide for C and C++'). Enforce with warnings, `clang-tidy` CERT checks, static analysers, code review, fuzzing and CI.

### 4.14. CERT C

The **SEI CERT C Coding Standard** (https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard) gives numbered rules with noncompliant and compliant examples. Rules used in this module: **STR31-C** guarantee that storage for strings has sufficient space for character data and the null terminator; **ARR30-C** do not form or use out-of-bounds pointers or array subscripts; **INT30-C** ensure unsigned integer operations do not wrap; **INT32-C** ensure signed integer operations do not overflow; **MEM30-C** do not access freed memory; **MEM31-C** free dynamically allocated memory exactly once; **MEM35-C** allocate sufficient memory for an object; **FIO30-C** exclude user input from format strings; **EXP34-C** do not dereference null pointers; **ERR33-C** detect and handle standard library errors.

### 4.15. Common Weakness Enumeration

**CWE** (https://cwe.mitre.org/) is a community catalog of software weakness types with stable IDs. Useful for communication, scanners and the annual **CWE Top 25**. Mapping for this module: CWE-120 buffer copy without checking size of input; CWE-121 stack-based buffer overflow; CWE-122 heap-based buffer overflow; CWE-125 out-of-bounds read; CWE-787 out-of-bounds write; CWE-190 integer overflow or wraparound; CWE-134 use of externally-controlled format string; CWE-416 use after free; CWE-415 double free; CWE-401 memory leak; CWE-476 NULL pointer dereference; CWE-20 improper input validation; CWE-22 path traversal; CWE-367 time-of-check time-of-use race.

## 5. Syntax and Rules

```c
/* checked allocation size */      if (n != 0 && count > SIZE_MAX / n) return NULL;  p = calloc(count, n);
/* bounded copy + truncation test */ int w = snprintf(dst, sizeof dst, "%s", src);  if (w < 0 || (size_t)w >= sizeof dst) /* truncated */;
/* never */                         printf(user);   /* always */ printf("%s", user);
/* free once */                     free(p); p = NULL;
```
Hardened build: `gcc -std=c17 -O2 -Wall -Wextra -Wformat=2 -Wformat-security -D_FORTIFY_SOURCE=2 -fstack-protector-strong -fPIE -pie -Wl,-z,relro,-z,now prog.c -o prog`.

## 6. Practical Examples

```c
/* length-prefixed packet: never trust the length field */
if (len > size - 1) return -1;       /* claimed length exceeds the data actually received */
if (len >= out_size) return -1;      /* and must fit the destination */
memcpy(out, data + 1, len); out[len] = '\0';
```

## 7. Source Code Explanation

The file [`secure_c_programming.c`](secure_c_programming.c) is the runnable companion to this README. Additional runnable programs in this folder: `vulnerable_examples.c`.

**`secure_c_programming.c`** executes the secure versions: `copy_checked` (bounded, terminated, reports truncation), `alloc_array` (refuses overflowing sizes), `SAFE_FREE`, a constant format string, `parse_port`, an allow-list `safe_filename` (rejects `../`, hidden files, spaces), a bounds-checked packet parser, `secure_zero` and `constant_time_equal`, then lists hardening mitigations. It compiles warning-free with the hardened flags above. **`vulnerable_examples.c`** contains six deliberately vulnerable functions (stack overflow, heap overflow, integer-overflow-to-heap-overflow, off-by-one, format string, use-after-free), each annotated with the bug and the fix. In the build environment it was compiled with ASan/UBSan and `stack-overflow`, `heap-overflow`, `int-overflow-alloc`, `off-by-one` and `use-after-free` each produced an AddressSanitizer report. Run it only on your own machine as a study aid.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic secure_c_programming.c -o secure_c_programming
./secure_c_programming
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g secure_c_programming.c -o secure_c_programming
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined secure_c_programming.c -o secure_c_programming_san
./secure_c_programming_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `secure_c_programming.exe`; run it as `./secure_c_programming.exe` (or `secure_c_programming.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== secure string handling ===
copy "short" into 8 bytes: ok -> "short"
copy long string into 8 bytes: truncation reported -> "far too" (terminated, no overflow)
snprintf truncation check: needed 10 chars, buffer holds 7 -> truncated, detected
avoid: gets (removed), strcpy/strcat/sprintf without size proof, scanf("%s"), strncpy as 'safe strcpy' (may not terminate). Prefer snprintf/memcpy with checked lengths.

=== integer overflow before allocation ===
alloc_array(SIZE_MAX/4+2, 4): rejected (naive n*4 would wrap to a tiny size, then writes overflow the heap)
alloc_array(100, 4): allocated, zeroed first element = 0
SAFE_FREE twice on the same variable: no double free (pointer was set to NULL)

=== format strings (CWE-134, FIO30-C) ===
%s%s%s%n
(printf(user_input) would let %n/%s read/write memory: always use a constant format string; -Wformat-security warns)

=== input validation (allow-lists, bounds) ===
parse_port: "8080"=1 "0"=0 "70000"=0 "80a"=0 ""=0
safe_filename: report-1.txt=1 ../etc/passwd=0 .hidden=0 "a b"=0 /abs=0
packet honest: 5, packet claiming 200 bytes but holding 1: -2 (rejected), tiny output buffer: -3

=== secrets and timing ===
secret wiped with a volatile loop: first byte now 0
constant_time_equal("abcd","abcd")=1 ("abcd","abce")=0

=== compiler/OS mitigations (defense in depth, NOT a substitute for correct code) ===
stack canaries -fstack-protector-strong | FORTIFY_SOURCE=2/3 with -O2 | PIE + ASLR | NX/DEP | full RELRO (-Wl,-z,relro,-z,now) | CFI (clang) | sanitizers in testing


======== vulnerable_examples.c (separate program: gcc ... vulnerable_examples.c -o vulnerable_examples) ========
cases: stack-overflow heap-overflow int-overflow-alloc off-by-one format-string use-after-free   (second argument = text)
```

## 10. Common Mistakes

**1. `strncpy` believed to be a safe `strcpy`**  
No terminator when the source is long; pads with zeros: wasteful and error-prone.

**2. Checking the size after the copy**  
The damage is done: check before.

**3. `malloc(count * size)` with unchecked multiplication**  
Use `calloc` or an overflow check.

**4. `printf(buf)`**  
Format string vulnerability.

**5. Trusting `Content-Length`/length fields**  
Validate against the real buffer.

**6. Freeing and continuing to use**  
Null the pointer and design ownership.

## 11. Best Practices

- Compile with warnings + hardening flags; test with sanitizers and fuzzing.
- Know the size of every buffer and carry it with the pointer.
- Check arithmetic before allocation and indexing.
- Validate with allow-lists at every trust boundary.
- Use constant format strings.
- Adopt SEI CERT C rules and enforce them in CI.

## 12. Practice Exercises

### Beginner (5)

1. Replace `strcpy` and `sprintf` in a short program with bounded versions.
   *Hint: `snprintf` and check its result.*
2. Find the bug: `char s[5]; strcpy(s, "hello");`.
   *Hint: Terminator needs 6 bytes.*
3. Write `parse_port` that rejects non-numeric and out-of-range text.
   *Hint: `strtol`.*
4. Show what `printf("%s", s)` fixes compared with `printf(s)`.
   *Hint: Format string.*
5. Run the `heap-overflow` case under ASan and name the CWE.
   *Hint: CWE-122.*

### Intermediate (3)

6. Write `safe_join_path(base, name)` that rejects `..`, absolute paths and over-long results.
   *Hint: Allow-list.*
7. Implement a safe `read_line` returning a malloc'd string with a maximum length.
   *Hint: Cap the growth.*
8. Use `__builtin_mul_overflow` (and C23 `ckd_mul` if available) to rewrite `alloc_array` and compare.

### Challenging (2)

9. Write a fuzz harness (`LLVMFuzzerTestOneInput` with libFuzzer or a simple random loop) for `parse_packet` and run it with ASan/UBSan for several minutes.
   *Hint: Mutate lengths.*
10. Audit a 100-line C program you wrote earlier against five CERT C rules and write a fix for each violation.
   *Hint: STR31-C, INT30-C, MEM31-C, FIO30-C, ERR33-C.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is a buffer overflow?
2. Stack vs heap overflow?
3. Why is `strncpy` not a safe `strcpy`?
4. How can integer overflow cause a heap overflow?
5. What is a format string vulnerability?
6. How do you prevent use-after-free?
7. Why is double free dangerous?
8. What is input validation best practice?
9. Name three mitigations.
10. Do mitigations replace secure code?
11. What is CWE vs CERT C?
12. Why not `memset` secrets before `free`?

### Answers

1. Writing or reading beyond the bounds of a buffer.
2. Stack: corrupts frames/return addresses; heap: corrupts adjacent chunks and metadata.
3. It may leave the destination unterminated and pads with zeros.
4. A wrapped size allocates too little memory while the loop uses the large count.
5. User text used as a printf format lets `%x/%s/%n` read or write memory.
6. Clear ownership, set pointers to NULL after free, avoid dangling aliases, test with ASan.
7. It corrupts allocator state and can lead to controlled allocations.
8. Allow-list checks of length, range and format at trust boundaries.
9. Stack canaries, ASLR, NX/DEP, FORTIFY_SOURCE, RELRO.
10. No: they raise exploitation cost only.
11. CWE catalogs weakness types; CERT C is a coding standard with rules.
12. The compiler may remove the dead store: use `explicit_bzero`/`memset_explicit`/a volatile loop.

## 14. Quick Revision

- Know every buffer's size; bound every copy.
- Check arithmetic before allocation.
- Constant format strings.
- One owner, free once, null after free.
- Validate with allow-lists.
- Enable warnings, sanitizers, hardening flags; follow CERT C.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [SEI CERT C Coding Standard (wiki)](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [CWE: Common Weakness Enumeration](https://cwe.mitre.org/)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
