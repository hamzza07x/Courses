/* Custom Memory Allocator: self-checking demo and stress test. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "allocator.h"

#define ARENA (64 * 1024)
static unsigned char arena[ARENA + 16];

static void report(const char *label)
{
    AllocStats s = alloc_stats();
    printf("%-34s in use: %5zu B in %2zu block(s) | free blocks: %zu, largest free: %5zu B | consistent: %s\n",
           label, s.bytes_in_use, s.blocks_in_use, s.free_blocks, s.largest_free, alloc_check() == 0 ? "yes" : "NO");
}

int main(void)
{
    if (alloc_init(arena + 3, ARENA) != 0) { puts("init failed"); return 1; }    /* deliberately misaligned start: the allocator aligns it */
    report("fresh arena");

    char *a = my_malloc(100), *b = my_malloc(200), *c = my_malloc(300);
    printf("alignment of results is 16: %s\n", ((uintptr_t)a % 16 == 0 && (uintptr_t)b % 16 == 0 && (uintptr_t)c % 16 == 0) ? "yes" : "NO");
    memset(a, 'A', 100); memset(b, 'B', 200); memset(c, 'C', 300);
    report("after 3 allocations");

    my_free(b);
    report("freed middle block (hole)");
    my_free(a);
    report("freed first block (coalesces with hole)");
    my_free(c);
    report("freed last block (all merged)");

    my_free(a);                                                                   /* double free: detected, not fatal */
    my_free((void *)(arena + 5));                                                 /* bad pointer: detected */
    printf("misuse events detected (double free + invalid pointer): %u\n", alloc_errors());

    int *nums = my_calloc(10, sizeof *nums); int zero = 1;
    for (int i = 0; i < 10; i++) if (nums[i]) zero = 0;
    printf("calloc zeroed memory: %s; calloc overflow request rejected: %s\n", zero ? "yes" : "NO", my_calloc(SIZE_MAX / 2, 4) == NULL ? "yes" : "NO");
    for (int i = 0; i < 10; i++) nums[i] = i * i;
    nums = my_realloc(nums, 100 * sizeof *nums);
    int kept = 1; for (int i = 0; i < 10; i++) if (nums[i] != i * i) kept = 0;
    printf("realloc preserved contents: %s\n", kept ? "yes" : "NO");
    my_free(nums);
    report("after calloc/realloc/free");

    /* randomized stress test against a shadow table: no overlap, no corruption, consistent heap */
    enum { SLOTS = 200 };
    unsigned char *ptr[SLOTS] = {0}; size_t len[SLOTS] = {0}; unsigned char fill[SLOTS] = {0};
    srand(12345);
    int failures = 0; size_t ok_allocs = 0, failed_allocs = 0;
    for (int step = 0; step < 20000; step++) {
        int i = rand() % SLOTS;
        if (ptr[i]) {
            for (size_t k = 0; k < len[i]; k++) if (ptr[i][k] != fill[i]) { failures++; break; }    /* contents intact? */
            my_free(ptr[i]); ptr[i] = NULL;
        } else {
            size_t n = 1 + (size_t)(rand() % 700);
            ptr[i] = my_malloc(n);
            if (ptr[i]) { len[i] = n; fill[i] = (unsigned char)(i + 1); memset(ptr[i], fill[i], n); ok_allocs++; } else failed_allocs++;
        }
        if (step % 2000 == 0 && alloc_check() != 0) failures++;
    }
    for (int i = 0; i < SLOTS; i++) { if (ptr[i]) my_free(ptr[i]); }
    AllocStats s = alloc_stats();
    printf("stress test: %zu allocations ok, %zu refused, corruption/consistency failures: %d\n", ok_allocs, failed_allocs, failures);
    printf("after freeing everything: %zu free block(s), largest free %zu B of %zu (full coalescing: %s)\n", s.free_blocks, s.largest_free, s.arena_size, s.free_blocks == 1 ? "yes" : "NO");
    return failures == 0 && s.free_blocks == 1 ? 0 : 1;
}
