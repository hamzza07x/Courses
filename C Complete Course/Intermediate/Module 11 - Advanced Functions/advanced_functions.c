/*
 * Module 11: Advanced Functions                    (C17)
 * Demonstrates: prototypes, call by value in depth, simulating call by
 * reference with pointers, direct/indirect/tail recursion, static
 * functions, function pointers, and modular design.
 */
#include <stdio.h>
#include <stdlib.h>

/* ---- prototypes (needed for indirect recursion: is_even <-> is_odd) ---- */
static int is_even(unsigned n);
static int is_odd(unsigned n);

/* ---- call by value vs simulated call by reference ---------------------- */
static void swap_wrong(int a, int b) { int t = a; a = b; b = t; (void)a; (void)b; }   /* swaps copies only */
static void swap_right(int *a, int *b) { int t = *a; *a = *b; *b = t; }                /* pointer = address passed BY VALUE */
static void stats(const int *v, size_t n, int *min, int *max, double *avg)           /* multiple results via pointers */
{
    int lo = v[0], hi = v[0]; long sum = 0;
    for (size_t i = 0; i < n; i++) { if (v[i] < lo) lo = v[i]; if (v[i] > hi) hi = v[i]; sum += v[i]; }
    *min = lo; *max = hi; *avg = (double)sum / (double)n;
}
static void reassign_pointer_wrong(int *p) { static int other = 999; p = &other; (void)p; }   /* only changes the local copy of p */
static void reassign_pointer_right(int **pp) { static int other = 999; *pp = &other; }

/* ---- recursion ---------------------------------------------------------- */
static unsigned long power_direct(unsigned long base, unsigned exp)                      /* direct recursion */
{
    if (exp == 0) return 1;
    unsigned long half = power_direct(base, exp / 2);                                    /* O(log n) depth */
    return (exp % 2 == 0) ? half * half : half * half * base;
}
static int is_even(unsigned n) { return n == 0 ? 1 : is_odd(n - 1); }                    /* indirect recursion */
static int is_odd(unsigned n)  { return n == 0 ? 0 : is_even(n - 1); }
static unsigned long fact_tail(unsigned n, unsigned long acc)                             /* tail recursion: call is the LAST action */
{
    if (n <= 1) return acc;
    return fact_tail(n - 1, acc * n);            /* GCC -O2 usually turns this into a loop; C does not guarantee it */
}

/* ---- static functions (internal linkage) -------------------------------- */
static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---- function pointers --------------------------------------------------- */
typedef int (*binary_op)(int, int);
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
static int apply(binary_op f, int a, int b) { return f(a, b); }
static int compare_ints(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);                    /* avoids overflow of x - y */
}

int main(void)
{
    printf("=== call by value vs pointers ===\n");
    int x = 1, y = 2;
    swap_wrong(x, y); printf("after swap_wrong: x=%d y=%d (unchanged)\n", x, y);
    swap_right(&x, &y); printf("after swap_right: x=%d y=%d\n", x, y);
    int data[] = {4, 9, 1, 7}, mn, mx; double av;
    stats(data, 4, &mn, &mx, &av);
    printf("stats: min=%d max=%d avg=%.2f (3 results through pointer parameters)\n", mn, mx, av);
    int local = 5; int *p = &local;
    reassign_pointer_wrong(p); printf("after reassign_pointer_wrong: *p=%d\n", *p);
    reassign_pointer_right(&p); printf("after reassign_pointer_right: *p=%d\n", *p);

    printf("\n=== recursion ===\n");
    printf("power_direct(2,30)=%lu, is_even(10)=%d is_odd(7)=%d (indirect)\n", power_direct(2, 30), is_even(10), is_odd(7));
    printf("fact_tail(10,1)=%lu (tail recursive)\n", fact_tail(10, 1));

    printf("\n=== static function and function pointers ===\n");
    printf("clamp(150,0,100)=%d clamp(-5,0,100)=%d\n", clamp(150, 0, 100), clamp(-5, 0, 100));
    binary_op table[2] = {add, mul};
    const char *names[2] = {"add", "mul"};
    for (int i = 0; i < 2; i++) printf("apply(%s, 6, 7) = %d\n", names[i], apply(table[i], 6, 7));
    int arr[] = {5, 2, 9, 1, 7};
    qsort(arr, 5, sizeof arr[0], compare_ints);              /* callback passed to the library */
    printf("qsort with callback: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");
    printf("\nModular programming: see how this file groups related functions; in real projects each group becomes a .c/.h pair (Module 22/29).\n");
    return 0;
}
