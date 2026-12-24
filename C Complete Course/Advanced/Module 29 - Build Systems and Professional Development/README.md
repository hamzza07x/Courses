# Module 29: Build Systems and Professional Development

> **Level:** Advanced | **C standard used:** C17 (overview of C89-C23) | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Real C programs have many files, libraries and platforms. This module shows how a project is built (compile, link, load), how to package code as static or shared libraries, how to automate builds with **Make** and **CMake**, how toolchains and cross-compilation work, how to use **Git** and document code, and how to write portable C across the standards from C89 to C23. The folder is a complete mini-project: a program, a library, a `Makefile` and a `CMakeLists.txt`.

## 2. Learning Objectives

By the end of this module you will be able to:

- Organize a multi-file C project with headers and a library.
- Build and use static (`.a`) and shared (`.so`/`.dll`/`.dylib`) libraries and explain linking and loading.
- Write Makefiles and a basic CMake project.
- Explain compiler toolchains and cross-compilation.
- Use Git, documentation comments and coding standards.
- Write portable C and describe the differences between C89, C99, C11, C17 and C23.

## 3. Prerequisites

Modules 16, 17, 22 (storage classes, preprocessor, linkage). Familiarity with a terminal.

## 4. Detailed Conceptual Explanation

### 4.1. Multi-file C projects

Split code into modules: `name.h` (public interface: prototypes, types, macros, include guard) and `name.c` (implementation, private helpers `static`). Each `.c` is compiled separately (`gcc -c`) to an object file, then linked. Benefits: separate compilation (rebuild only what changed), encapsulation, reuse, parallel work. Rules: include a module's own header first in its `.c`, never define variables in headers, avoid circular includes (forward-declare), keep headers minimal and self-contained.

### 4.2. Static libraries

A **static library** (`libname.a`, Windows `.lib`) is an archive of object files: `ar rcs libgreet.a libgreet.o`. The linker copies the needed object files into the executable. Pros: single self-contained binary, no version mismatch at run time. Cons: larger binaries, every program has its own copy, updates need relinking. Link with `-L. -lgreet` or name the archive explicitly (`libgreet.a`); if both `.a` and `.so` exist, `-l` prefers the shared one.

### 4.3. Shared libraries and Linking and loading

A **shared library** (`libname.so` on Linux, `.dylib` macOS, `.dll` Windows) is loaded at run time and shared among processes. Build: compile with `-fPIC` (position-independent code), then `gcc -shared -o libgreet.so libgreet_pic.o`. Link with `-L. -lgreet`. **Linking** (done by `ld`) resolves symbols between objects and libraries and records dependencies; **loading** (done by the dynamic loader `ld.so`) maps the libraries into the process at start-up, using search paths: `RPATH/RUNPATH` (`-Wl,-rpath,'$ORIGIN'`), `LD_LIBRARY_PATH`, `/etc/ld.so.conf`. Inspect with `ldd`, `nm -D`, `objdump -T`, `readelf -d`. `dlopen/dlsym` load plug-ins at run time.

### 4.4. Static vs dynamic linking

| | Static | Dynamic |
|---|---|---|
| Binary size | larger | smaller |
| Deployment | one file | needs the library present (right version) |
| Updates/security fixes | relink and redistribute | replace the library once |
| Start-up | slightly faster | loader work, symbol resolution |
| Memory | each process has a copy | code pages shared |
| Licensing | may impose obligations (e.g. LGPL) | usually easier |
Musl/embedded/containers often favor static; OS distributions favor dynamic.

### 4.5. Makefiles and GNU Make

`make` rebuilds targets whose prerequisites are newer. A rule: `target: prerequisites` followed by a **tab**-indented recipe. Useful features: variables (`CC`, `CFLAGS`, `LDFLAGS`, `LDLIBS`), pattern rules (`%.o: %.c`), automatic variables (`$@` target, `$<` first prerequisite, `$^` all), `.PHONY` targets (`all`, `clean`, `test`), `-j` parallel builds, dependency generation (`-MMD -MP`) so header changes trigger rebuilds. See the `Makefile` in this folder: `make`, `make test`, `make clean`. Docs: GNU Make manual.

### 4.6. CMake

A **build-system generator**: `CMakeLists.txt` describes targets and CMake generates Makefiles, Ninja files or IDE projects (Linux, macOS, Windows). Core commands: `cmake_minimum_required`, `project`, `add_library(name STATIC|SHARED files)`, `add_executable`, `target_link_libraries`, `target_include_directories`, `target_compile_options`, `set(CMAKE_C_STANDARD 17)`, `enable_testing`/`add_test`. Out-of-source builds: `cmake -S . -B build && cmake --build build`. Prefer **target-based** commands over global flags. Note: CMake is not installed in the environment that produced this course, so the provided `CMakeLists.txt` was written to the documented syntax but not executed here.

### 4.7. Compiler toolchains

A **toolchain** is the set of tools that turn source into binaries: compiler (`gcc`, `clang`, MSVC `cl`), assembler (`as`), linker (`ld`, `lld`), archiver (`ar`), `objdump`/`nm`/`readelf`/`strip`, C library (glibc, musl, UCRT, newlib), headers and a debugger. Targets are named by a **triple** such as `x86_64-linux-gnu`, `aarch64-linux-gnu`, `arm-none-eabi`, `x86_64-w64-mingw32`. Check with `gcc -dumpmachine`.

### 4.8. Cross-compilation

Building on one machine (the **host**) for another (the **target**): use a cross toolchain (`aarch64-linux-gnu-gcc`, `arm-none-eabi-gcc`, `x86_64-w64-mingw32-gcc`) and the target's sysroot (libraries and headers); test with an emulator (`qemu-user`) or the real device. In CMake use a toolchain file (`CMAKE_SYSTEM_NAME`, `CMAKE_C_COMPILER`, `CMAKE_FIND_ROOT_PATH`). Pitfalls: build-time helper programs must run on the host, endianness/word size differ, configure scripts that try to run test programs.

### 4.9. Version control with Git

Track history, branch and collaborate. Daily workflow: `git init` / `git clone`, `git status`, `git add`, `git commit -m "clear message"`, `git switch -c feature`, `git diff`, `git log --oneline --graph`, `git merge`/`git rebase`, `git push`/`git pull`, `git tag v1.0`. Put build outputs in `.gitignore` (see `example.gitignore`), keep commits small and focused, write messages in the imperative ('Fix off-by-one in parser'), review before merging, never commit secrets, and use `git bisect` to find the commit that introduced a bug.

### 4.10. Code documentation

Document the **interface**, not the obvious: purpose, parameters, return value, error behavior, ownership/lifetime, thread safety. Use Doxygen-style comments in headers (`/** @brief ... @param ... @return ... */`, see `libgreet.h`) and generate HTML with `doxygen`. Add a README (what, build, usage, tests), keep comments truthful as code changes, and prefer self-explanatory names over comments that restate code.

### 4.11. Coding standards

A standard makes code consistent and safer: naming, formatting (`clang-format`), file layout, error handling, memory ownership rules, banned functions. Well-known sets: **SEI CERT C** (security), **MISRA C** (safety-critical/automotive), the Linux kernel coding style, GNU coding standards, Google C++ style (partly applicable). Enforce with `clang-format`, `clang-tidy`, `cppcheck`, compiler warnings and code review.

### 4.12. Portable C programming

Write to the standard (`-std=c17 -Wpedantic`), not to one compiler. Use `<stdint.h>`/`<inttypes.h>` for exact sizes and `PRIu64`-style formats, `size_t`/`ptrdiff_t`, avoid assumptions about `char` signedness, endianness, struct layout, `long` size (4 bytes on 64-bit Windows, 8 on 64-bit Linux) or pointer size; isolate OS-specific code behind small wrappers and `#ifdef _WIN32/__linux__/__APPLE__`; use `_Static_assert` for assumptions; avoid compiler extensions or wrap them (`__attribute__`); test on several compilers (GCC, Clang, MSVC) and platforms.

### 4.13. C89 and C90

ANSI X3.159-1989 / ISO 9899:1990: the first standard. Declarations only at the start of a block, `/* */` comments only, no `long long`, no `<stdint.h>`/`<stdbool.h>`, implicit `int` and implicit function declarations tolerated, `gets` present. Still the baseline for very old compilers and some embedded toolchains.

### 4.14. C99

Added `//` comments, mixed declarations and code, `for (int i...)`, `long long`, `<stdint.h>`, `<stdbool.h>`/`_Bool`, `inline`, `restrict`, variable-length arrays, designated initializers, compound literals, flexible array members, `snprintf`, `__func__`, `<complex.h>`, `<tgmath.h>`, hexadecimal floats. Removed implicit int and implicit function declarations (compilers still often accept them with a warning, so use `-std=c99 -pedantic-errors`).

### 4.15. C11

Added `_Generic`, `_Static_assert`, `_Alignas/_Alignof`, `_Noreturn`, anonymous structs/unions, `<stdatomic.h>` and `<threads.h>` (optional: check `__STDC_NO_ATOMICS__`/`__STDC_NO_THREADS__`), bounds-checking Annex K (optional, rarely implemented), `aligned_alloc`, `quick_exit`, `char16_t/char32_t`; `gets` removed. VLAs became optional.

### 4.16. C17

ISO/IEC 9899:2018 (informally C17/C18): a **technical-corrigendum release** of C11 with defect fixes and **no new features**. Use `-std=c17` as the safe default for modern portable code.

### 4.17. C23

ISO/IEC 9899:2024. Highlights: `bool`, `true`, `false`, `nullptr`/`nullptr_t`, `typeof`, `constexpr` objects, `auto` type inference, `static_assert` without message, `alignas`/`alignof`/`thread_local` as keywords, `#embed`, `#elifdef`/`#elifndef`, `#warning`, binary literals `0b1010`, digit separators `1'000'000`, `[[attributes]]` (`[[nodiscard]]`, `[[maybe_unused]]`, `[[fallthrough]]`, `[[deprecated]]`), `enum` with fixed underlying type, `_BitInt(N)`, `<stdckdint.h>` (checked arithmetic), `memset_explicit`, `memccpy`, `strdup`, `strndup`, UTF-8 `char8_t`/`u8` literals, `()` meaning `(void)` for parameter lists, two's complement mandated, removal of K&R function definitions and trigraphs. Use `-std=c2x` (GCC 9-13) or `-std=c23` (GCC 14+) and check compiler support before relying on features.

## 5. Syntax and Rules

```bash
gcc -c libgreet.c -o libgreet.o && ar rcs libgreet.a libgreet.o            # static library
gcc -fPIC -c libgreet.c -o libgreet_pic.o && gcc -shared -o libgreet.so libgreet_pic.o   # shared library
gcc main.c libgreet.a -o app_static                                       # link the archive
gcc main.c -L. -lgreet -Wl,-rpath,'$ORIGIN' -o app_shared                 # link and find .so next to the binary
make            make test            make clean        cmake -S . -B build && cmake --build build
```
Makefile rule: `target: deps` newline TAB `recipe`.

## 6. Practical Examples

```make
%.o: %.c libgreet.h
	$(CC) $(CFLAGS) -c $< -o $@
```

## 7. Source Code Explanation

The file [`build_systems_and_professional_development.c`](build_systems_and_professional_development.c) is the runnable companion to this README.

`build_systems_and_professional_development.c` is the program; it prints which C standard it was compiled with (detected through `__STDC_VERSION__`), summarizes C89-C23, notes portability rules and the platform macro, and calls the library in `libgreet.c/.h`. `libgreet.h` shows Doxygen-style documentation and the include-guard pattern. The `Makefile` builds `libgreet.a`, `libgreet.so` (with `-fPIC`), `app_static` and `app_shared` (with an `$ORIGIN` rpath) and runs a smoke test; it was executed in the build environment (GNU Make, GCC 13), including checking with `ldd` that the static binary has no `libgreet` dependency and the shared one does. `CMakeLists.txt` is the CMake equivalent (CMake was not available to run here). `example.gitignore` shows a typical ignore list.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic build_systems_and_professional_development.c libgreet.c -o build_systems_and_professional_development
./build_systems_and_professional_development
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g build_systems_and_professional_development.c libgreet.c -o build_systems_and_professional_development
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined build_systems_and_professional_development.c libgreet.c -o build_systems_and_professional_development_san
./build_systems_and_professional_development_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `build_systems_and_professional_development.exe`; run it as `./build_systems_and_professional_development.exe` (or `build_systems_and_professional_development.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== language standards (C89/C90, C99, C11, C17, C23) ===
compiled as: C17 (__STDC_VERSION__ = 201710L)
C89/C90: ISO 1990 baseline, declarations at block start, /* */ comments only
C99    : // comments, mixed declarations, long long, <stdint.h>, <stdbool.h>, VLAs, designated initializers, inline, restrict
C11    : _Generic, _Static_assert, <threads.h>/<stdatomic.h> (optional), _Alignas, anonymous structs, gets() removed
C17    : defect-fix release of C11: no new features, the safe 'default modern C'
C23    : bool/true/false/nullptr/typeof/constexpr keywords, #embed, binary literals 0b101, digit separators 1'000, <stdckdint.h>, auto type inference, [[attributes]]

=== portable C programming ===
rules: stick to a standard (-std=c17 -pedantic), use <stdint.h> for exact sizes, never assume sizeof(int)/long/pointer, no unaligned or type-punning pointer casts,
       isolate platform code behind #ifdef + small wrapper functions, use size_t/ptrdiff_t, use %zu/%td/PRIu32 formats, avoid compiler extensions (or wrap them).
platform macro: __linux__ (Linux)

=== multi-file project using a library ===
Hello, Course! (needed 14 chars) from libgreet 1.2
small buffer: got "Hello", full message needs 17 chars -> truncation detected: yes

Build-system notes are in the README: static (.a) vs shared (.so/.dll/.dylib) libraries, linking and loading, Makefiles, CMake, toolchains, cross-compilation, Git, documentation and coding standards.
```

## 10. Common Mistakes

**1. Defining globals in headers**  
Multiple-definition link errors.

**2. Linking `-lname` when both .a and .so exist**  
The shared library wins; name the archive to force static.

**3. Forgetting `-fPIC` for a shared library**  
Relocation errors on most 64-bit platforms.

**4. Spaces instead of a TAB in a Makefile recipe**  
'missing separator' error.

**5. Shared library not found at run time**  
Use rpath or `LD_LIBRARY_PATH`; check with `ldd`.

**6. Committing build artifacts**  
Use `.gitignore`.

## 11. Best Practices

- Use `-std=c17 -Wall -Wextra -Wpedantic` in every build system.
- Generate header dependencies (`-MMD -MP`).
- Out-of-source builds.
- Pin and document compiler/standard versions.
- Version control everything except generated files.
- Test on at least two compilers/platforms.

## 12. Practice Exercises

### Beginner (5)

1. Split a program into `main.c`, `math_utils.c`, `math_utils.h` and build it.
   *Hint: Include guard.*
2. Create `libmath.a` with `ar` and link a program with it.
   *Hint: `ar rcs`.*
3. Write a Makefile with `all` and `clean`.
   *Hint: TAB-indented recipes.*
4. Print which C standard your compiler used.
   *Hint: `__STDC_VERSION__`.*
5. Initialize a Git repository, commit, and add a `.gitignore`.
   *Hint: `git init`, `git add`, `git commit`.*

### Intermediate (3)

6. Build the shared library, run with and without the rpath, and use `ldd` to explain the difference.
   *Hint: `LD_LIBRARY_PATH`.*
7. Add automatic header dependency tracking to the Makefile.
   *Hint: `-MMD -MP` and `-include $(DEPS)`.*
8. Create a CMake project with a library, an executable and a test, and build it out of source.
   *Hint: `add_test`.*

### Challenging (2)

9. Cross-compile the project for another architecture (e.g. `aarch64-linux-gnu-gcc` or MinGW) and run it under QEMU/Wine or explain why you can't.
   *Hint: Install the cross compiler.*
10. Write a plug-in system using `dlopen`/`dlsym` where each plug-in `.so` provides a `greet` function.
   *Hint: Link with `-ldl` on older glibc.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Why compile files separately?
2. Static vs shared library?
3. Why `-fPIC`?
4. What does `ar rcs` do?
5. Linking vs loading?
6. What does `make` rebuild?
7. What are `$@`, `$<`, `$^`?
8. What is CMake?
9. What is cross-compilation?
10. C17 vs C11?
11. Name three C23 features.
12. How to make C portable?

### Answers

1. Faster incremental builds, encapsulation, reuse.
2. Copied into the executable vs loaded at run time and shared.
3. Position-independent code is required for shared libraries.
4. Creates/updates an archive with an index.
5. Symbol resolution at build time vs mapping libraries at program start.
6. Targets whose prerequisites are newer.
7. Target, first prerequisite, all prerequisites.
8. A build-system generator producing Makefiles/Ninja/IDE projects.
9. Building on a host for a different target platform.
10. C17 only fixes defects; no new features.
11. `nullptr`, `bool/true/false` keywords, `#embed`, `typeof`, binary literals.
12. Stick to the standard, use fixed-width types, isolate platform code, avoid assumptions.

## 14. Quick Revision

- Header = interface, source = implementation; one definition.
- `ar rcs` static; `-fPIC -shared` dynamic.
- Make: rules, variables, pattern rules, .PHONY.
- CMake generates builds; use targets.
- Toolchain triple and sysroot for cross-compilation.
- C89 -> C99 -> C11 -> C17 (fixes) -> C23 (modernization).

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [GNU Make manual](https://www.gnu.org/software/make/manual/)
- [CMake documentation](https://cmake.org/cmake/help/latest/)
- [Pro Git book](https://git-scm.com/book/en/v2)
- [Doxygen manual](https://www.doxygen.nl/manual/)
- [C standards status (WG14)](https://www.open-std.org/jtc1/sc22/wg14/)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
