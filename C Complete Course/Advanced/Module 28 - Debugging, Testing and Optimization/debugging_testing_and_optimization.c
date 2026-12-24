/*
 * Module 28: Debugging, Testing and Optimization    (C17)
 * Demonstrates: assertions, a tiny unit-test framework, integration tests, defensive programming,
 * allocation accounting (memory profiling idea), and measured optimization.
 * Companion file bugs_for_sanitizers.c contains INTENTIONAL bugs to practice with ASan/UBSan/GDB/Valgrind.
 * Build: gcc -std=c17 -Wall -Wextra -Wpedantic -g debugging_testing_and_optimization.c -o dto
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <errno.h>
#include <limits.h>
#include <time.h>

/* ---------------- tiny unit-test framework (macros) ----------------------- */
static int tests_run, tests_failed;
#define EXPECT_EQ(actual, expected) do { tests_run++; long long a_ = (long long)(actual), e_ = (long long)(expected); \
    if (a_ != e_) { tests_failed++; printf("    FAIL %s:%d  %s == %lld, expected %lld\n", __FILE__, __LINE__, #actual, a_, e_); } } while (0)
#define EXPECT_STR(actual, expected) do { tests_run++; if (strcmp((actual), (expected)) != 0) { tests_failed++; printf("    FAIL line %d: \"%s\" != \"%s\"\n", __LINE__, (actual), (expected)); } } while (0)

/* ---------------- code under test ----------------------------------------- */
static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static void reverse(char *s) { size_t n = strlen(s); for (size_t i = 0; i < n / 2; i++) { char t = s[i]; s[i] = s[n - 1 - i]; s[n - 1 - i] = t; } }

typedef enum { PARSE_OK = 0, PARSE_EMPTY, PARSE_INVALID, PARSE_RANGE } ParseStatus;
static ParseStatus parse_int(const char *s, int *out)             /* defensive: validates input, never crashes, reports why */
{
    if (!s || !out) return PARSE_INVALID;
    if (*s == '\0') return PARSE_EMPTY;
    char *end; errno = 0;
    long v = strtol(s, &end, 10);
    if (*end != '\0' || end == s) return PARSE_INVALID;
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX) return PARSE_RANGE;
    *out = (int)v; return PARSE_OK;
}
static int safe_divide(int a, int b, int *result)                  /* returns 0 on success; avoids UB for b==0 and INT_MIN/-1 */
{
    if (!result || b == 0 || (a == INT_MIN && b == -1)) return -1;
    *result = a / b; return 0;
}
/* tiny integration target: tokenize "3 + 4 * 2" style input and evaluate left to right */
static int eval_left_to_right(const char *expr, int *result)
{
    int acc = 0, rhs; char op = '+'; const char *p = expr; char tok[16];
    while (*p) {
        while (isspace((unsigned char)*p)) p++;
        if (!*p) break;
        size_t n = 0;
        while (*p && !isspace((unsigned char)*p) && n < sizeof tok - 1) tok[n++] = *p++;
        tok[n] = '\0';
        if (strlen(tok) == 1 && strchr("+-*", tok[0])) { op = tok[0]; continue; }
        if (parse_int(tok, &rhs) != PARSE_OK) return -1;
        if (op == '+') acc += rhs; else if (op == '-') acc -= rhs; else acc *= rhs;
    }
    *result = acc; return 0;
}

static void run_unit_tests(void)
{
    printf("  unit tests (one function at a time, including edge cases):\n");
    EXPECT_EQ(clamp(5, 0, 10), 5); EXPECT_EQ(clamp(-3, 0, 10), 0); EXPECT_EQ(clamp(99, 0, 10), 10);
    char s1[] = "abc", s2[] = "", s3[] = "x"; reverse(s1); reverse(s2); reverse(s3);
    EXPECT_STR(s1, "cba"); EXPECT_STR(s2, ""); EXPECT_STR(s3, "x");
    int v = 0;
    EXPECT_EQ(parse_int("123", &v), PARSE_OK); EXPECT_EQ(v, 123);
    EXPECT_EQ(parse_int("", &v), PARSE_EMPTY); EXPECT_EQ(parse_int("12x", &v), PARSE_INVALID);
    EXPECT_EQ(parse_int("99999999999", &v), PARSE_RANGE); EXPECT_EQ(parse_int(NULL, &v), PARSE_INVALID);
    int q;
    EXPECT_EQ(safe_divide(7, 2, &q), 0); EXPECT_EQ(q, 3); EXPECT_EQ(safe_divide(1, 0, &q), -1); EXPECT_EQ(safe_divide(INT_MIN, -1, &q), -1);
}
static void run_integration_tests(void)
{
    printf("  integration tests (several units working together):\n");
    int r = 0;
    EXPECT_EQ(eval_left_to_right("3 + 4 * 2", &r), 0); EXPECT_EQ(r, 14);
    EXPECT_EQ(eval_left_to_right("10 - 3 - 2", &r), 0); EXPECT_EQ(r, 5);
    EXPECT_EQ(eval_left_to_right("3 + x", &r), -1);
}

/* ---------------- allocation accounting: a very simple memory profiler ------ */
static size_t alloc_calls, free_calls, bytes_requested;
static void *counted_malloc(size_t n) { alloc_calls++; bytes_requested += n; return malloc(n); }
static void counted_free(void *p) { if (p) free_calls++; free(p); }

/* ---------------- optimization: algorithmic change beats micro-tuning -------- */
#define PIECES 20000
static double seconds_since(clock_t start) { return (double)(clock() - start) / CLOCKS_PER_SEC; }
static size_t build_slow(char *buf)                                /* strcat rescans the whole string each time: O(n^2) */
{
    buf[0] = '\0';
    for (int i = 0; i < PIECES; i++) strcat(buf, "ab");
    return strlen(buf);
}
static size_t build_fast(char *buf)                                /* keep the end pointer: O(n) */
{
    char *end = buf;
    for (int i = 0; i < PIECES; i++) { memcpy(end, "ab", 2); end += 2; }
    *end = '\0';
    return (size_t)(end - buf);
}

int main(void)
{
    printf("=== compiler warnings and GCC flags ===\n");
    printf("  -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wformat=2 -Wstrict-prototypes -Werror (CI)\n  -g debug info | -O0 debug / -O2 release | -fsanitize=address,undefined | -fsanitize=thread | -fanalyzer (static analysis, GCC 10+) | -DNDEBUG disables assert\n");

    printf("\n=== assertions ===\n");
    int x = 5;
    assert(x > 0 && "x must be positive");                       /* programmer-error check: aborts with file/line, compiled out by -DNDEBUG */
    printf("  assert passed. Use assert for impossible states, NOT for user input or recoverable errors; never put side effects inside assert().\n");

    printf("\n=== unit and integration testing ===\n");
    run_unit_tests(); run_integration_tests();
    printf("  %d checks run, %d failed -> %s\n", tests_run, tests_failed, tests_failed ? "FAILURES" : "all passed");

    printf("\n=== defensive programming ===\n");
    int dummy; printf("  safe_divide(10,0) rejected: %s; parse_int(\"abc\") reported: %s; NULL arguments handled without crashing\n",
                      safe_divide(10, 0, &dummy) != 0 ? "yes" : "no", parse_int("abc", &dummy) == PARSE_INVALID ? "invalid" : "?");
    printf("  principles: validate inputs at boundaries, check every return value, fail early with clear messages, initialize everything, minimize scope/mutability, assert invariants, no magic numbers.\n");

    printf("\n=== memory profiling (allocation accounting) ===\n");
    char *a = counted_malloc(100), *b = counted_malloc(2000); counted_free(a);
    printf("  allocations=%zu frees=%zu bytes requested=%zu -> unfreed blocks=%zu (a leak report: this program 'forgets' b on purpose, then frees it)\n", alloc_calls, free_calls, bytes_requested, alloc_calls - free_calls);
    counted_free(b);
    printf("  real tools: valgrind --leak-check=full ./prog | valgrind --tool=massif (heap over time) | ASan/LeakSanitizer | heaptrack.\n");

    printf("\n=== performance profiling and optimization ===\n");
    char *buf = malloc(2 * PIECES + 1);
    if (!buf) return EXIT_FAILURE;
    clock_t t0 = clock(); size_t n1 = build_slow(buf); double slow = seconds_since(t0);
    t0 = clock(); size_t n2 = build_fast(buf); double fast = seconds_since(t0);
    printf("  same result length (%zu == %zu): %s; O(n) version faster than O(n^2) version: %s\n", n1, n2, n1 == n2 ? "yes" : "NO", fast < slow ? "yes" : "no");
    free(buf);
    printf("  workflow: make it correct -> measure (gprof -pg, perf record/report, valgrind --tool=callgrind, clock_gettime) -> fix the hottest spot -> measure again.\n");
    printf("  techniques: better algorithm/data structure, avoid repeated work, cache-friendly loops (row-major), fewer allocations, -O2/-O3, `restrict`, inline small hot functions.\n");

    printf("\n=== debugging tools (not runnable inside this program) ===\n");
    printf("  gdb ./dto: break main | run | next/step | print var | bt (stack trace) | watch var (watchpoint) | tbreak | info locals | finish\n");
    printf("  core dumps: ulimit -c unlimited; run; gdb ./dto core (post-mortem backtrace). Sanitizers: see bugs_for_sanitizers.c.\n");
    printf("  readability: small functions, meaningful names, consistent style (clang-format), comments for 'why', tests as documentation.\n");
    return tests_failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
