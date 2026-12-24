/*
 * Module 28: INTENTIONALLY BUGGY practice program. Never copy these patterns.
 * Usage: ./bugs <case>      (no argument lists the cases)
 * Build for hunting bugs:  gcc -std=c17 -g -O0 -fsanitize=address,undefined bugs_for_sanitizers.c -o bugs
 * Also try: gdb ./bugs, valgrind ./bugs <case> (non-sanitizer build), gcc -fanalyzer.
 * Each case is a documented memory-safety/UB bug class; the sanitizer report tells you where.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static void heap_overflow(void)   { int *a = malloc(4 * sizeof *a); if (!a) return; a[4] = 1; free(a); }                          /* write 1 past the end */
static void stack_overflow_(void) { int a[4] = {0}; volatile int idx = 4; a[idx] = 1; (void)a; }                                  /* stack buffer overflow */
static void use_after_free(void)  { int *volatile p = malloc(sizeof *p); if (!p) return; *p = 1; free(p); printf("%d\n", *p); }
static void double_free(void)     { char *volatile p = malloc(8); if (!p) return; free(p); free(p); }
static void leak(void)            { void *p = malloc(32); (void)p; }                                                              /* LeakSanitizer reports at exit */
static void signed_overflow(void) { volatile int x = INT_MAX; x = x + 1; printf("%d\n", x); }                                     /* UBSan: signed integer overflow */
static void null_deref(void)      { volatile int *p = NULL; printf("%d\n", *p); }
static void bad_shift(void)       { volatile int s = 40; printf("%d\n", 1 << s); }                                                /* UBSan: shift exponent too large */
static void uninit_read(void)     { int x; int *volatile p = &x; if (*p > 0) puts("positive"); else puts("not positive"); }     /* MSan/valgrind territory, ASan/UBSan do not catch */

int main(int argc, char *argv[])
{
    static const struct { const char *name; void (*fn)(void); const char *what; } cases[] = {
        {"heap-overflow", heap_overflow, "ASan: heap-buffer-overflow"}, {"stack-overflow", stack_overflow_, "UBSan: index 4 out of bounds for type 'int [4]' (with -fsanitize=undefined; ASan reports stack-buffer-overflow if the bounds check is off)"},
        {"use-after-free", use_after_free, "ASan: heap-use-after-free"}, {"double-free", double_free, "ASan: attempting double-free"},
        {"leak", leak, "LeakSanitizer: detected memory leaks"}, {"signed-overflow", signed_overflow, "UBSan: signed integer overflow"},
        {"null-deref", null_deref, "UBSan/ASan: null pointer / SEGV"}, {"bad-shift", bad_shift, "UBSan: shift exponent 40 is too large"},
        {"uninit-read", uninit_read, "valgrind: conditional jump depends on uninitialized value"},
    };
    if (argc != 2) {
        puts("Practice cases (run each with the sanitizer build and read the report):");
        for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) printf("  %-16s expected tool report: %s\n", cases[i].name, cases[i].what);
        return 0;
    }
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) if (strcmp(argv[1], cases[i].name) == 0) { cases[i].fn(); return 0; }
    fprintf(stderr, "unknown case '%s'\n", argv[1]);
    return 1;
}
