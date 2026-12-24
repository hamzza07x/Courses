/*
 * Module 22: Advanced C Language Concepts          (C17; atomics need C11+)
 * Build: gcc -std=c17 -Wall -Wextra -Wpedantic advanced_c_language_concepts.c geometry_util.c -o adv -lm
 * Two translation units demonstrate the compilation model and linkage.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdalign.h>
#include <stddef.h>
#include <string.h>
#include "geometry_util.h"

_Static_assert(sizeof(int) >= 2, "int must be at least 16 bits");       /* compile-time check (C11) */
_Static_assert(CHAR_BIT == 8, "this demo assumes 8-bit bytes");

/* ---------- 1. variadic functions ---------------------------------------- */
static double average(int count, ...)
{
    va_list ap;                         /* state object */
    va_start(ap, count);                /* initialize: 'count' is the last named parameter */
    double sum = 0;
    for (int i = 0; i < count; i++) sum += va_arg(ap, double);   /* arguments undergo default promotions: float->double, char->int */
    va_end(ap);                         /* MUST be called */
    return count ? sum / count : 0.0;
}
static void log_msg(const char *fmt, ...) __attribute__((format(printf, 1, 2)));   /* GCC extension: format checking */
static void log_msg(const char *fmt, ...)
{
    va_list ap; va_start(ap, fmt);
    printf("[log] "); vprintf(fmt, ap); printf("\n");
    va_end(ap);
}

/* ---------- 2. flexible array member -------------------------------------- */
typedef struct { size_t len; int items[]; } IntBuf;        /* the array has no size: allocated together with the header */
static IntBuf *intbuf_create(size_t n)
{
    IntBuf *b = malloc(sizeof *b + n * sizeof b->items[0]);
    if (b) { b->len = n; for (size_t i = 0; i < n; i++) b->items[i] = (int)(i * i); }
    return b;
}

/* ---------- 3. _Generic, compound literals, designated initializers -------- */
#define TYPE_NAME(x) _Generic((x), int: "int", double: "double", char: "char", const char *: "string", default: "other")
#define ABS_ANY(x) _Generic((x), int: abs, long: labs, double: fabs)(x)

typedef struct { int id; const char *name; double score; } Entry;
static void print_entry(const Entry *e) { printf("{id=%d name=%s score=%.1f}", e->id, e->name, e->score); }

/* ---------- 4. const, volatile, restrict, inline -------------------------- */
static void add_arrays(int n, int *restrict out, const int *restrict a, const int *restrict b)   /* promise: no overlap */
{
    for (int i = 0; i < n; i++) out[i] = a[i] + b[i];
}
static inline int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

static void demo_compilation_model(void)
{
    printf("=== compilation model, linkage, headers ===\n");
    printf("Each .c file + its #includes is ONE translation unit compiled alone to an object file; the linker joins them.\n");
    Vec2 a = {3, 4}, b = {1, 1};
    printf("vec2_length({3,4}) = %.1f (function defined in geometry_util.c, declared in the header)\n", vec2_length(a));
    Vec2 s = vec2_add(a, b);                                /* static inline from the header */
    printf("vec2_add -> (%.0f,%.0f); library: %s\n", s.x, s.y, geometry_version);
    printf("declaration = introduces a name/type (can repeat); definition = allocates storage / supplies the body (exactly once for external linkage).\n");
    printf("C has no C++-style One Definition Rule text: instead, an external-linkage identifier must have exactly one definition in the whole program; violations are a link error or undefined behavior.\n");
}

static void demo_sequencing_and_conversions(void)
{
    printf("\n=== sequence points, promotions, conversions ===\n");
    int i = 0;
    int j = (i++, i + 10);                                   /* comma operator has a sequence point: i is 1 here */
    printf("comma operator: j=%d (well-defined); 'i = i++ + 1' would be undefined (two unsequenced modifications)\n", j);
    int k = 0; int t = (k = 5) && (k > 3);                   /* && has a sequence point after its left operand */
    printf("&& sequences left before right: t=%d\n", t);
    unsigned char c1 = 200, c2 = 100;
    printf("integer promotions: c1 + c2 = %d (computed as int, not wrapped to 8 bits); sizeof(c1+c2)=%zu\n", c1 + c2, sizeof(c1 + c2));
    int neg = -1;
    printf("usual arithmetic conversions: in (-1 < 1u) the int -1 is converted to unsigned = %u, so that comparison is FALSE (the compiler warns with -Wsign-compare)\n", (unsigned)neg);
    printf("long + float -> float: %.1f; int / int -> int: %d; int / double -> double: %.2f\n", 1L + 0.5f, 7 / 2, 7 / 2.0);
}

static int checked_add(int a, int b, int *out)
{
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) return 0;   /* test BEFORE adding: avoids UB */
    *out = a + b; return 1;
}

static void demo_overflow_and_floats(void)
{
    printf("\n=== integer overflow and floating point ===\n");
    int r = 0;
    int ok1 = checked_add(INT_MAX, 1, &r);
    int ok2 = checked_add(100, 23, &r);
    printf("checked_add(INT_MAX,1) -> %s; checked_add(100,23) -> %s (%d)\n", ok1 ? "ok" : "overflow detected", ok2 ? "ok" : "overflow", r);
    unsigned u = UINT_MAX; u++;
    printf("unsigned wrap-around is defined: UINT_MAX+1 = %u; signed overflow is undefined and may be optimized away\n", u);
    float f = 16777216.0f;
    printf("float precision: 16777216.0f + 1.0f = %.1f (the +1 is lost, only %d digits)\n", (double)(f + 1.0f), FLT_DIG);
    double big = 1e16;
    printf("double: 1e16 + 1 = %.1f (spacing between doubles near 1e16 is 2)\n", big + 1.0);
    double tenth_sum = 0;
    for (int q = 0; q < 10; q++) tenth_sum += 0.1;
    printf("sum of 0.1 ten times == 1.0 ? %s (it is %.17g)\n", tenth_sum == 1.0 ? "yes" : "no", tenth_sum);
    printf("NaN != NaN: %d, 1.0/0.0 = %f (IEEE infinity)\n", NAN != NAN, 1.0 / 0.0);
}

static void demo_qualifiers_and_inline(void)
{
    printf("\n=== const / volatile / restrict / inline ===\n");
    const int limit = 10;                                    /* read-only through this name */
    volatile int hardware_reg = 7;                           /* every access is a real memory access (device registers, signal handlers) */
    int a[4] = {1, 2, 3, 4}, b[4] = {10, 20, 30, 40}, out[4];
    add_arrays(4, out, a, b);
    printf("const=%d volatile=%d restrict add_arrays -> %d %d %d %d; clamp(99,0,limit)=%d\n", limit, hardware_reg, out[0], out[1], out[2], out[3], clamp(99, 0, limit));
    printf("volatile does NOT make code thread-safe and is not an atomic; restrict is a promise, breaking it is UB.\n");
}

static void demo_generic_compound_designated(void)
{
    printf("\n=== _Generic, compound literals, designated initializers ===\n");
    printf("TYPE_NAME: %s %s %s %s\n", TYPE_NAME(1), TYPE_NAME(2.5), TYPE_NAME('x'), TYPE_NAME("hi"));
    printf("ABS_ANY(-5)=%d ABS_ANY(-2.5)=%.1f\n", ABS_ANY(-5), ABS_ANY(-2.5));
    print_entry(&(Entry){.id = 7, .name = "temp", .score = 9.5});       /* compound literal: unnamed object, block lifetime */
    printf("\n");
    Entry table[4] = {[2] = {.id = 2, .name = "third"}, [0] = {1, "first", 3.0}};   /* designated array initializers; rest zero */
    for (int i = 0; i < 4; i++) { printf("table[%d]=", i); print_entry(&table[i]); printf("%s", i < 3 ? " " : "\n"); }
    int *tmp = (int[]){3, 1, 2};                              /* compound literal of array type */
    printf("array compound literal: %d %d %d\n", tmp[0], tmp[1], tmp[2]);
}

static void demo_variadic_flexible(void)
{
    printf("\n=== variadic functions and flexible array members ===\n");
    printf("average(3, 1.0, 2.0, 6.0) = %.2f\n", average(3, 1.0, 2.0, 6.0));
    log_msg("variadic wrapper with vprintf: %d items, %s", 3, "ok");
    IntBuf *b = intbuf_create(5);
    if (b) { printf("flexible array member: len=%zu items:", b->len); for (size_t i = 0; i < b->len; i++) printf(" %d", b->items[i]); printf(" (sizeof(IntBuf)=%zu excludes the array)\n", sizeof(IntBuf)); free(b); }
}

static void demo_atomics_alignment(void)
{
    printf("\n=== atomics, static assertions, alignment ===\n");
    atomic_int counter = ATOMIC_VAR_INIT(0);
    atomic_fetch_add(&counter, 5);
    int expected = 5;
    int swapped = atomic_compare_exchange_strong(&counter, &expected, 50);
    printf("atomic_int: after +5 and CAS(5->50): value=%d swapped=%d (lock-free: %s)\n", atomic_load(&counter), swapped, atomic_is_lock_free(&counter) ? "yes" : "no");
    _Atomic double shared = 1.5;                             /* any suitable type can be _Atomic */
    printf("_Atomic double = %.1f\n", (double)shared);
    alignas(32) char aligned_buf[8];
    printf("alignas(32): offset %% 32 = %zu; _Alignof(double)=%zu; _Static_assert passed at compile time (see top of file)\n", (size_t)((uintptr_t)aligned_buf % 32), _Alignof(double));
}

int main(void)
{
    demo_compilation_model();
    demo_sequencing_and_conversions();
    demo_overflow_and_floats();
    demo_qualifiers_and_inline();
    demo_generic_compound_designated();
    demo_variadic_flexible();
    demo_atomics_alignment();
    return 0;
}
