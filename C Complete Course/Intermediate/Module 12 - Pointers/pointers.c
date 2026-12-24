/*
 * Module 12: Pointers                               (C17)
 * Demonstrates: addresses, &, *, arithmetic, NULL, void*, comparison,
 * arrays/strings/functions, pointer-to-pointer, arrays of pointers, const
 * variants, and the classic errors (shown only in comments / safely).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void demo_basics(void)
{
    int value = 42;
    int *p = &value;                      /* p holds the address of value */
    printf("=== basics ===\n");
    printf("value=%d *p=%d  (p points to value: %s)\n", value, *p, p == &value ? "yes" : "no");
    *p = 99;                              /* writing through the pointer changes value */
    printf("after *p = 99, value=%d\n", value);
    printf("sizeof(int)=%zu sizeof(int*)=%zu sizeof(char*)=%zu (pointers have their own size)\n", sizeof(int), sizeof p, sizeof(char *));
    printf("an address printed with %%p: %s\n", p != NULL ? "(non-null, varies per run)" : "(null)");
}

static void demo_arithmetic_arrays(void)
{
    int a[5] = {10, 20, 30, 40, 50};
    int *p = a;                           /* array name decays to &a[0] */
    printf("\n=== arithmetic and arrays ===\n");
    printf("*p=%d *(p+1)=%d *(p+4)=%d  a[2]==*(a+2): %d\n", *p, *(p + 1), *(p + 4), a[2] == *(a + 2));
    int *q = &a[4];
    printf("q - p = %td elements (type ptrdiff_t); p < q: %d\n", q - p, p < q);
    for (int *it = a; it < a + 5; it++) printf("%d ", *it);
    printf("\nsizeof a = %zu but sizeof p = %zu: an array is NOT a pointer\n", sizeof a, sizeof p);
    char c[3] = {'x', 'y', 'z'};
    char *pc = c; double d[2] = {1.5, 2.5}; double *pd = d;
    printf("pc+1 moves %td byte, pd+1 moves %zu bytes (scaled by the pointed-to type)\n", (char *)(pc + 1) - (char *)pc, sizeof *pd);
}

static void demo_strings(void)
{
    const char *s = "pointer";
    size_t len = 0;
    printf("\n=== pointers and strings ===\n");
    for (const char *p = s; *p != '\0'; p++) len++;
    printf("length of \"%s\" counted with a pointer = %zu\n", s, len);
    char buf[16]; char *dst = buf; const char *src = "copy me";
    while ((*dst++ = *src++) != '\0') { }                 /* idiomatic strcpy loop */
    printf("pointer copy: %s\n", buf);
}

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static int *largest(int *arr, size_t n)                    /* returns a pointer INTO the caller's array: safe */
{
    int *best = arr;
    for (size_t i = 1; i < n; i++) if (arr[i] > *best) best = &arr[i];
    return best;
}

static void demo_functions_and_levels(void)
{
    int a = 1, b = 2;
    printf("\n=== pointers and functions, pointer to pointer ===\n");
    swap(&a, &b); printf("swap -> a=%d b=%d\n", a, b);
    int nums[] = {3, 8, 5}; int *m = largest(nums, 3);
    *m = 0;                                               /* modifies nums[1] */
    printf("largest set to 0 -> %d %d %d\n", nums[0], nums[1], nums[2]);
    int x = 7, *px = &x, **ppx = &px;
    **ppx = 70;
    printf("pointer to pointer: x=%d *px=%d **ppx=%d\n", x, *px, **ppx);
}

static void demo_void_null_pointer_arrays(void)
{
    printf("\n=== void*, NULL, array of pointers ===\n");
    int i = 5; double d = 2.5;
    void *gp = &i;                                        /* generic pointer: cannot be dereferenced directly */
    printf("void* to int: %d\n", *(int *)gp);
    gp = &d;
    printf("same void* now to double: %.1f\n", *(double *)gp);
    int *np = NULL;
    if (np == NULL) printf("NULL pointer check before use: safe, nothing dereferenced\n");
    const char *words[] = {"alpha", "beta", "gamma"};      /* array of pointers */
    for (size_t k = 0; k < 3; k++) printf("%s%s", words[k], k < 2 ? ", " : "\n");
    printf("pointer comparison: &words[0] < &words[2] is %d (valid: same array)\n", &words[0] < &words[2]);
}

static void demo_const(void)
{
    int a = 1, b = 2;
    const int *p1 = &a;                  /* pointer to const int: can't change *p1, can retarget p1 */
    int *const p2 = &a;                  /* const pointer to int: can change *p2, can't retarget p2 */
    const int *const p3 = &a;            /* neither */
    printf("\n=== const forms ===\n");
    p1 = &b;                             /* ok */
    *p2 = 10;                            /* ok */
    /* *p1 = 5;   error: assignment of read-only location
       p2 = &b;   error: assignment of read-only variable
       *p3 = 5; p3 = &b;  both errors */
    printf("*p1=%d *p2=%d *p3=%d  (read the declaration right-to-left)\n", *p1, *p2, *p3);
}

static void demo_errors(void)
{
    printf("\n=== common pointer errors (safe demonstration) ===\n");
    int *heap = malloc(sizeof *heap);
    if (!heap) return;
    *heap = 5;
    free(heap);
    heap = NULL;                         /* cure for DANGLING pointers: null after free */
    printf("after free, pointer set to NULL (%s)\n", heap == NULL ? "no dangling pointer" : "?");
    /* int *wild;  *wild = 1;     WILD pointer: uninitialized, UB -> always initialize to a valid address or NULL
       int *d(void){int x=1; return &x;}  DANGLING: address of a dead local -> UB
       *np  with np == NULL        NULL dereference: UB (usually a crash) */
    printf("wild = uninitialized pointer, dangling = pointer to freed/dead object, null deref = crash\n");
}

int main(void)
{
    demo_basics();
    demo_arithmetic_arrays();
    demo_strings();
    demo_functions_and_levels();
    demo_void_null_pointer_arrays();
    demo_const();
    demo_errors();
    return 0;
}
