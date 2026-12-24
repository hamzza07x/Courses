/*
 * Module 29: Build Systems and Professional Development     (C17)
 * main program of a small multi-file project: build_systems_and_professional_development.c + libgreet.c/.h
 * Build manually : gcc -std=c17 -Wall -Wextra -Wpedantic build_systems_and_professional_development.c libgreet.c -o app
 * Build with make: make            (see Makefile: static library, shared library, tests, clean)
 * Build with CMake: cmake -S . -B build && cmake --build build   (see CMakeLists.txt)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "libgreet.h"

/* ---------- which language standard did we compile with? -------------------- */
static const char *standard_name(void)
{
#if defined(__STDC_VERSION__)
#  if   __STDC_VERSION__ >= 202311L
    return "C23";
#  elif __STDC_VERSION__ >= 201710L
    return "C17";
#  elif __STDC_VERSION__ >= 201112L
    return "C11";
#  elif __STDC_VERSION__ >= 199901L
    return "C99";
#  else
    return "C94/C95";
#  endif
#else
    return "C89/C90";
#endif
}

static void demo_standards(void)
{
    printf("=== language standards (C89/C90, C99, C11, C17, C23) ===\n");
    printf("compiled as: %s (__STDC_VERSION__ = %ldL)\n",
#ifdef __STDC_VERSION__
           standard_name(), (long)__STDC_VERSION__);
#else
           standard_name(), 0L);
#endif
    printf("C89/C90: ISO 1990 baseline, declarations at block start, /* */ comments only\n");
    printf("C99    : // comments, mixed declarations, long long, <stdint.h>, <stdbool.h>, VLAs, designated initializers, inline, restrict\n");
    printf("C11    : _Generic, _Static_assert, <threads.h>/<stdatomic.h> (optional), _Alignas, anonymous structs, gets() removed\n");
    printf("C17    : defect-fix release of C11: no new features, the safe 'default modern C'\n");
    printf("C23    : bool/true/false/nullptr/typeof/constexpr keywords, #embed, binary literals 0b101, digit separators 1'000, <stdckdint.h>, auto type inference, [[attributes]]\n");
#if defined(__STDC_NO_THREADS__)
    printf("this implementation does not provide <threads.h> (__STDC_NO_THREADS__ defined)\n");
#endif
}

/* ---------- portability: fixed-size types and checked assumptions ----------- */
_Static_assert(CHAR_BIT == 8, "this project assumes 8-bit bytes");
_Static_assert(sizeof(uint32_t) == 4, "uint32_t must be 4 bytes");

static void demo_portability(void)
{
    printf("\n=== portable C programming ===\n");
    printf("rules: stick to a standard (-std=c17 -pedantic), use <stdint.h> for exact sizes, never assume sizeof(int)/long/pointer, no unaligned or type-punning pointer casts,\n");
    printf("       isolate platform code behind #ifdef + small wrapper functions, use size_t/ptrdiff_t, use %%zu/%%td/PRIu32 formats, avoid compiler extensions (or wrap them).\n");
#if defined(_WIN32)
    printf("platform macro: _WIN32 (Windows)\n");
#elif defined(__linux__)
    printf("platform macro: __linux__ (Linux)\n");
#elif defined(__APPLE__)
    printf("platform macro: __APPLE__ (macOS)\n");
#else
    printf("platform macro: other\n");
#endif
}

/* ---------- using our library ------------------------------------------------ */
static void demo_library(void)
{
    char buf[32];
    printf("\n=== multi-file project using a library ===\n");
    int need = greet("Course", buf, sizeof buf);
    printf("%s (needed %d chars) from %s\n", buf, need, greet_version());
    char tiny[6]; need = greet("Truncated", tiny, sizeof tiny);
    printf("small buffer: got \"%s\", full message needs %d chars -> truncation detected: %s\n", tiny, need, (size_t)need >= sizeof tiny ? "yes" : "no");
}

int main(void)
{
    demo_standards();
    demo_portability();
    demo_library();
    printf("\nBuild-system notes are in the README: static (.a) vs shared (.so/.dll/.dylib) libraries, linking and loading, Makefiles, CMake, toolchains, cross-compilation, Git, documentation and coding standards.\n");
    return 0;
}
