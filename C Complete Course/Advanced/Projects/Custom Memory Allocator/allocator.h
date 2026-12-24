#ifndef ALLOCATOR_H
#define ALLOCATOR_H
#include <stddef.h>

/* A teaching allocator that manages ONE fixed-size arena with a first-fit explicit free list,
 * block splitting and immediate coalescing of neighbors. Not thread-safe. 16-byte aligned results. */
typedef struct {
    size_t arena_size;      /* total bytes managed */
    size_t bytes_in_use;    /* sum of payload sizes of allocated blocks */
    size_t blocks_in_use;
    size_t free_blocks;
    size_t largest_free;    /* payload bytes of the largest free block (fragmentation indicator) */
} AllocStats;

int    alloc_init(void *arena, size_t size);          /* returns 0 on success; arena must stay valid */
void  *my_malloc(size_t size);                        /* NULL if no fit */
void  *my_calloc(size_t n, size_t size);              /* overflow-checked, zeroed */
void  *my_realloc(void *p, size_t size);              /* grows in place when the next block is free */
void   my_free(void *p);                              /* free(NULL) allowed; detects double free (returns silently, counts error) */
AllocStats alloc_stats(void);
int    alloc_check(void);                             /* heap consistency check: returns 0 if consistent */
unsigned alloc_errors(void);                          /* number of detected misuse events (double free, bad pointer) */
#endif
