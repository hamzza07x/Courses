/*
 * Module 13: Memory Management                      (C17)
 * Demonstrates: stack vs heap, storage durations, malloc/calloc/realloc/
 * free, a growable array, leaks, double free, use-after-free (explained,
 * not executed), fragmentation idea, and safe habits.
 * Test with: gcc -std=c17 -g -fsanitize=address,undefined memory_management.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int static_counter = 0;                    /* static storage duration: whole program */

static void demo_durations(void)
{
    int automatic = 1;                           /* automatic: lives until the block ends (stack) */
    static int calls = 0;                        /* static local: keeps value between calls */
    calls++; static_counter++;
    printf("automatic=%d static local calls=%d static_counter=%d\n", automatic, calls, static_counter);
}

static void demo_malloc_calloc(void)
{
    printf("\n=== malloc / calloc / free ===\n");
    size_t n = 5;
    int *a = malloc(n * sizeof *a);                /* uninitialized memory, check the result! */
    int *z = calloc(n, sizeof *z);                 /* zero-initialized, overflow-checked n*size */
    if (!a || !z) { fprintf(stderr, "allocation failed\n"); free(a); free(z); return; }
    for (size_t i = 0; i < n; i++) a[i] = (int)(i * i);
    printf("malloc'd (after assigning): ");
    for (size_t i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\ncalloc'd (zeroed): ");
    for (size_t i = 0; i < n; i++) printf("%d ", z[i]);
    printf("\n");
    free(a); free(z);                              /* each successful allocation needs exactly one free */
    a = z = NULL;                                  /* avoid dangling pointers */
}

/* A growable integer array: the standard realloc pattern. */
typedef struct { int *data; size_t size, capacity; } IntVec;

static int vec_push(IntVec *v, int value)
{
    if (v->size == v->capacity) {
        size_t newcap = v->capacity ? v->capacity * 2 : 2;
        int *tmp = realloc(v->data, newcap * sizeof *tmp);   /* never assign directly: on failure v->data would leak */
        if (!tmp) return 0;
        v->data = tmp; v->capacity = newcap;
    }
    v->data[v->size++] = value;
    return 1;
}

static void demo_realloc(void)
{
    printf("\n=== realloc: growable array ===\n");
    IntVec v = {NULL, 0, 0};
    for (int i = 1; i <= 10; i++) {
        size_t before = v.capacity;
        if (!vec_push(&v, i * 10)) { free(v.data); return; }
        if (v.capacity != before) printf("  grew capacity %zu -> %zu at size %zu\n", before, v.capacity, v.size);
    }
    printf("contents: ");
    for (size_t i = 0; i < v.size; i++) printf("%d ", v.data[i]);
    printf("\n");
    free(v.data);
}

static char *duplicate(const char *s)               /* ownership: the CALLER must free the result */
{
    size_t n = strlen(s) + 1;
    char *copy = malloc(n);
    if (copy) memcpy(copy, s, n);
    return copy;
}

static void demo_ownership(void)
{
    printf("\n=== ownership ===\n");
    char *d = duplicate("owned by the caller");
    if (!d) return;
    printf("%s\n", d);
    free(d);
}

static void demo_bugs_explained(void)
{
    printf("\n=== classic bugs (explained, intentionally NOT executed) ===\n");
    puts("memory leak      : malloc without free; the pointer is lost when it goes out of scope");
    puts("double free      : free(p); free(p);  -> undefined behavior, can corrupt the allocator");
    puts("use-after-free   : free(p); p[0] = 1;  -> undefined behavior; set p = NULL after free");
    puts("buffer overflow  : writing past n bytes of a malloc(n) block");
    puts("fragmentation    : many small alloc/free cycles leave unusable gaps between live blocks");
    puts("free(NULL) is allowed and does nothing: the safe way to clean up optional pointers");
}

static void demo_stack_vs_heap(void)
{
    printf("\n=== stack vs heap ===\n");
    int on_stack[4] = {1, 2, 3, 4};
    int *on_heap = malloc(sizeof on_stack);
    if (!on_heap) return;
    memcpy(on_heap, on_stack, sizeof on_stack);
    printf("stack array is freed automatically; heap array lives until free(): heap[3]=%d\n", on_heap[3]);
    puts("stack: fast, small, automatic, LIFO | heap: large, manual, flexible lifetime, slower");
    free(on_heap);
}

int main(void)
{
    demo_durations(); demo_durations();
    demo_malloc_calloc();
    demo_realloc();
    demo_ownership();
    demo_stack_vs_heap();
    demo_bugs_explained();
    return 0;
}
