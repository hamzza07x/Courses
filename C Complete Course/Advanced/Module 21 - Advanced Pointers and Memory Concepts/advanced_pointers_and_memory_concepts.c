/*
 * Module 21: Advanced Pointers and Memory Concepts  (C17)
 * Demonstrates: complex declarations, pointer to array, arrays of pointers,
 * function pointers and callbacks, functions returning pointers, generic
 * code with void*, aliasing, effective type, alignment, memory layout,
 * stack frames, heap behavior and the three kinds of "unclear" behavior.
 * Everything executed here is well-defined; undefined cases are only described.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdalign.h>
#include <stddef.h>

/* ---------- 1. complex declarations: read them inside-out --------------- */
typedef int (*Callback)(int);                 /* typedef tames function-pointer syntax */
static int twice(int x) { return 2 * x; }
static int negate(int x) { return -x; }
static int (*pick(int want_twice))(int)       /* function returning a pointer to a function (int)->int */
{
    return want_twice ? twice : negate;
}

static int *find_first_even(int *a, size_t n)   /* function returning a pointer into the caller's array */
{
    for (size_t i = 0; i < n; i++) if (a[i] % 2 == 0) return &a[i];
    return NULL;
}

static void demo_declarations(void)
{
    printf("=== complex declarations ===\n");
    int arr[4] = {1, 3, 6, 9};
    int (*row)[4] = &arr;                       /* pointer to an array of 4 ints */
    int *ptrs[3] = {&arr[0], &arr[1], &arr[2]}; /* array of 3 pointers to int */
    int (*ops[2])(int) = {twice, negate};       /* array of 2 function pointers */
    printf("sizeof(*row)=%zu (whole array) vs sizeof(ptrs)=%zu (3 pointers)\n", sizeof *row, sizeof ptrs);
    printf("(*row)[2]=%d *ptrs[1]=%d ops[1](5)=%d pick(1)(7)=%d\n", (*row)[2], *ptrs[1], ops[1](5), pick(1)(7));
    int *e = find_first_even(arr, 4);
    printf("first even element is %d at index %td\n", e ? *e : -1, e ? e - arr : -1);
    printf("read right-to-left: 'int *(*fp)(void)' = fp is a pointer to a function (void) returning pointer to int\n");
}

/* ---------- 2. callbacks and generic code via void* --------------------- */
static void for_each(const int *a, size_t n, void (*fn)(int, void *), void *ctx)   /* callback + user context */
{
    for (size_t i = 0; i < n; i++) fn(a[i], ctx);
}
static void add_to_sum(int v, void *ctx) { *(long *)ctx += v; }

static void generic_swap(void *a, void *b, size_t size)      /* works for ANY object type */
{
    unsigned char tmp[64]; unsigned char *x = a, *y = b;
    if (size > sizeof tmp) return;
    memcpy(tmp, x, size); memcpy(x, y, size); memcpy(y, tmp, size);
}
static const void *generic_max(const void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))
{
    const unsigned char *p = base, *best = p;
    for (size_t i = 1; i < n; i++) if (cmp(p + i * size, best) > 0) best = p + i * size;
    return best;
}
static int cmp_double(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }

static void demo_generic(void)
{
    printf("\n=== callbacks and void* generic programming ===\n");
    int v[5] = {4, 8, 15, 16, 23}; long sum = 0;
    for_each(v, 5, add_to_sum, &sum);
    printf("callback with context: sum=%ld\n", sum);
    double d1 = 1.5, d2 = 9.25; char s1[8] = "left", s2[8] = "right";
    generic_swap(&d1, &d2, sizeof d1); generic_swap(s1, s2, sizeof s1);
    printf("generic_swap: doubles %.2f %.2f, strings %s %s\n", d1, d2, s1, s2);
    double ds[] = {2.5, 99.5, -4.0};
    printf("generic_max over doubles = %.1f\n", *(const double *)generic_max(ds, 3, sizeof ds[0], cmp_double));
}

/* ---------- 3. aliasing, effective type, alignment ---------------------- */
static void demo_aliasing_alignment(void)
{
    printf("\n=== aliasing, effective type, alignment ===\n");
    float f = 1.0f; uint32_t bits;
    /* uint32_t *p = (uint32_t *)&f; *p;   <- violates STRICT ALIASING (UB): the effective type of f is float */
    memcpy(&bits, &f, sizeof bits);                           /* the portable, defined way to reinterpret bytes */
    printf("bits of 1.0f via memcpy = 0x%08X\n", (unsigned)bits);
    unsigned char *bytes = (unsigned char *)&f;               /* char types may alias ANY object */
    printf("first byte of f viewed as unsigned char = 0x%02X (char access is always allowed)\n", bytes[0]);
    int a[3] = {1, 2, 3};
    int *p = a, *q = a;                                       /* two pointers aliasing one object: legal, same type */
    *p = 10;
    printf("aliasing p and q: *q=%d after *p=10 (compiler must assume this is possible unless 'restrict' says otherwise)\n", *q);
    void *m = malloc(16);                                     /* allocated storage has NO effective type until written */
    if (m) { *(int *)m = 7; printf("malloc'd storage gets effective type int by the store: %d\n", *(int *)m); free(m); }
    printf("alignof(char)=%zu alignof(short)=%zu alignof(int)=%zu alignof(double)=%zu alignof(max_align_t)=%zu\n",
           alignof(char), alignof(short), alignof(int), alignof(double), alignof(max_align_t));
    alignas(16) unsigned char buf[32];
    printf("alignas(16) buffer address %% 16 = %zu (guaranteed 0)\n", (size_t)((uintptr_t)buf % 16));
    printf("A misaligned access (e.g. int* at an odd address) is undefined behavior even if your CPU tolerates it.\n");
}

/* ---------- 4. memory layout and stack frames --------------------------- */
int g_initialized = 42;                 /* .data   */
int g_zero;                             /* .bss    */
static const char g_text[] = "ro";      /* .rodata */

static int depth_probe(int depth, uintptr_t *first, uintptr_t *last)
{
    int local = depth;                  /* each call gets its own frame holding 'local' */
    if (depth == 0) *first = (uintptr_t)&local;
    if (depth == 3) { *last = (uintptr_t)&local; return local; }
    return depth_probe(depth + 1, first, last);
}

static void demo_layout(void)
{
    printf("\n=== memory layout and stack frames ===\n");
    int local = 1; int *heap = malloc(sizeof *heap);
    if (!heap) return;
    printf("regions (addresses differ per run, so only classification is shown):\n");
    printf("  global initialized -> .data, global zero-init -> .bss, string literal/const array -> .rodata\n");
    printf("  local variable -> stack, malloc block -> heap, function code -> .text\n");
    uintptr_t first = 0, last = 0;
    depth_probe(0, &first, &last);
    printf("probing 4 nested calls: distinct frame addresses observed = %s (compiler- and build-dependent)\n", first != last ? "yes" : "no");
    printf("stack direction (up or down), frame size and layout are NOT specified by the C standard; debuggers and sanitizers even change them\n");
    printf("sizeof g_initialized=%zu g_zero=%zu g_text=%zu | local=%d | heap block obtained: %s\n", sizeof g_initialized, sizeof g_zero, sizeof g_text, local, heap ? "yes" : "no");
    free(heap);
    printf("heap internals: malloc keeps hidden headers/bookkeeping before each block (size, flags), splits and coalesces free chunks in bins;\n");
    printf("  that is why overflows corrupt allocator metadata and why free() needs the exact pointer malloc returned.\n");
}

/* ---------- 5. undefined, unspecified, implementation-defined ----------- */
static int noisy(const char *tag, int v) { printf("[eval %s]", tag); return v; }
static int add2(int a, int b) { return a + b; }

static void demo_behaviors(void)
{
    printf("\n=== the three kinds of non-guaranteed behavior ===\n");
    printf("implementation-defined (documented by the compiler): sizeof(int)=%zu, char is %s, -7>>1 = %d\n",
           sizeof(int), ((char)-1 < 0) ? "signed" : "unsigned", -7 >> 1);
    printf("unspecified (any valid order, no need to document): ");
    int r = add2(noisy("A", 1), noisy("B", 2));
    printf(" -> %d (order of argument evaluation may differ between compilers)\n", r);
    printf("undefined (NO guarantees at all, never do these): signed overflow, out-of-bounds access, NULL dereference,\n");
    printf("  use after free, data races, modifying a string literal, unsequenced modifications like i = i++ + 1, strict-aliasing violations.\n");
    printf("A compiler may assume UB never happens and optimize on that assumption: e.g. 'if (x + 1 > x)' may be folded to true for signed int.\n");
}

int main(void)
{
    demo_declarations();
    demo_generic();
    demo_aliasing_alignment();
    demo_layout();
    demo_behaviors();
    return 0;
}
