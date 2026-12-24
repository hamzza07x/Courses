/*
 * Module 09: Arrays                                 (C17)
 * Demonstrates: 1-D arrays, initialization, traversal, input/output,
 * min/max, searching, sorting, 2-D/3-D arrays, arrays and functions.
 */
#include <stdio.h>
#include <stddef.h>

#define SIZE 8

static void print_array(const int a[], size_t n)       /* array parameter is really a pointer */
{
    for (size_t i = 0; i < n; i++) printf("%d%s", a[i], i + 1 < n ? " " : "");
    printf("\n");
}

static void find_min_max(const int a[], size_t n, int *min, int *max)
{
    *min = *max = a[0];
    for (size_t i = 1; i < n; i++) {
        if (a[i] < *min) *min = a[i];
        if (a[i] > *max) *max = a[i];
    }
}

static int linear_search(const int a[], size_t n, int key)
{
    for (size_t i = 0; i < n; i++) if (a[i] == key) return (int)i;
    return -1;
}

static int binary_search(const int a[], size_t n, int key)   /* requires a SORTED array */
{
    size_t lo = 0, hi = n;                                   /* search in [lo, hi) */
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;                     /* avoids overflow of lo+hi */
        if (a[mid] == key) return (int)mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    return -1;
}

static void bubble_sort(int a[], size_t n)
{
    for (size_t pass = 0; pass + 1 < n; pass++) {
        int swapped = 0;
        for (size_t i = 0; i + 1 < n - pass; i++)
            if (a[i] > a[i + 1]) { int t = a[i]; a[i] = a[i + 1]; a[i + 1] = t; swapped = 1; }
        if (!swapped) break;                                 /* already sorted */
    }
}

static void demo_basics(void)
{
    int a[5] = {10, 20, 30};                /* remaining elements are zero-initialized */
    int b[] = {1, 2, 3, 4};                 /* size deduced: 4 */
    int c[SIZE] = {0};                      /* all zero */
    int d[5] = {[2] = 7, [4] = 9};          /* C99 designated initializers */
    printf("a: "); print_array(a, 5);
    printf("b has %zu elements (sizeof b / sizeof b[0])\n", sizeof b / sizeof b[0]);
    printf("c: "); print_array(c, SIZE);
    printf("d: "); print_array(d, 5);
    a[1] = 99;                              /* index from 0 to n-1; a[5] would be UB */
    printf("after a[1]=99, a[1]=%d, last element a[4]=%d\n", a[1], a[4]);
}

static void demo_2d(void)
{
    int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int t[3][2];
    printf("matrix 2x3:\n");
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 3; c++) { printf("%3d", m[r][c]); t[c][r] = m[r][c]; }
        printf("\n");
    }
    printf("transpose 3x2:\n");
    for (int r = 0; r < 3; r++) { for (int c = 0; c < 2; c++) printf("%3d", t[r][c]); printf("\n"); }
    int cube[2][2][2] = {{{1,2},{3,4}},{{5,6},{7,8}}};     /* multidimensional: 3 indexes */
    printf("cube[1][0][1] = %d, total elements = %zu\n", cube[1][0][1], sizeof cube / sizeof(int));
}

int main(void)
{
    demo_basics();

    int data[SIZE] = {42, 7, 19, 3, 88, 25, 61, 14};
    int min, max;
    printf("\ndata: ");               print_array(data, SIZE);
    find_min_max(data, SIZE, &min, &max);
    printf("min=%d max=%d\n", min, max);
    int sum = 0; for (size_t i = 0; i < SIZE; i++) sum += data[i];
    printf("sum=%d average=%.2f\n", sum, (double)sum / SIZE);
    printf("linear_search(19)=%d linear_search(100)=%d\n", linear_search(data, SIZE, 19), linear_search(data, SIZE, 100));
    bubble_sort(data, SIZE);
    printf("sorted: ");               print_array(data, SIZE);
    printf("binary_search(61)=%d binary_search(5)=%d\n", binary_search(data, SIZE, 61), binary_search(data, SIZE, 5));
    int rev[SIZE];
    for (size_t i = 0; i < SIZE; i++) rev[i] = data[SIZE - 1 - i];
    printf("reversed copy: ");        print_array(rev, SIZE);
    printf("\n");
    demo_2d();
    return 0;
}
