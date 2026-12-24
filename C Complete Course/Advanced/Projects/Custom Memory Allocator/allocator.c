#include "allocator.h"
#include <stdint.h>
#include <string.h>

#define ALIGN 16u
#define MAGIC_USED 0xA110C8EDu
#define MAGIC_FREE 0xF4EEB10Cu

/* Every block starts with a header and the blocks tile the arena back to back, so the next block is at (char*)b + b->size.
 * 'size' is the TOTAL block size including the header; payload starts right after the header. */
typedef struct Block {
    size_t size;
    size_t prev_size;          /* total size of the physically previous block (0 for the first) -> O(1) backward coalescing */
    uint32_t magic;
    uint32_t pad;
} Block;
#define HDR ((sizeof(Block) + ALIGN - 1) / ALIGN * ALIGN)

static unsigned char *base;
static size_t total;
static unsigned errors;

static size_t round_up(size_t n) { return (n + ALIGN - 1) / ALIGN * ALIGN; }
static Block *next_block(Block *b) { size_t off = (size_t)((unsigned char *)b - base) + b->size; return off >= total ? NULL : (Block *)(base + off); }
static Block *prev_block(Block *b) { return b->prev_size ? (Block *)((unsigned char *)b - b->prev_size) : NULL; }
static void *payload(Block *b) { return (unsigned char *)b + HDR; }

int alloc_init(void *arena, size_t size)
{
    uintptr_t addr = (uintptr_t)arena, aligned = (addr + ALIGN - 1) / ALIGN * ALIGN;
    if (!arena || size < aligned - addr + HDR + ALIGN) return -1;
    base = (unsigned char *)aligned;
    total = (size - (aligned - addr)) / ALIGN * ALIGN;
    errors = 0;
    Block *b = (Block *)base;
    b->size = total; b->prev_size = 0; b->magic = MAGIC_FREE; b->pad = 0;
    return 0;
}

void *my_malloc(size_t size)
{
    if (!base || size == 0 || size > total) return NULL;
    size_t need = HDR + round_up(size);
    for (Block *b = (Block *)base; b; b = next_block(b)) {                    /* first fit over the physical block list */
        if (b->magic != MAGIC_FREE || b->size < need) continue;
        if (b->size >= need + HDR + ALIGN) {                                   /* split: remainder becomes a new free block */
            Block *rest = (Block *)((unsigned char *)b + need);
            rest->size = b->size - need; rest->prev_size = need; rest->magic = MAGIC_FREE; rest->pad = 0;
            Block *after = next_block(rest);
            if (after) after->prev_size = rest->size;
            b->size = need;
        }
        b->magic = MAGIC_USED;
        return payload(b);
    }
    return NULL;
}

static Block *header_of(void *p)                                               /* validate a user pointer before trusting it */
{
    if (!p) return NULL;
    unsigned char *c = p;
    if (c < base + HDR || c >= base + total || ((uintptr_t)c % ALIGN) != 0) return NULL;
    Block *b = (Block *)(c - HDR);
    if (b->magic != MAGIC_USED && b->magic != MAGIC_FREE) return NULL;
    return b;
}

void my_free(void *p)
{
    if (!p) return;
    Block *b = header_of(p);
    if (!b) { errors++; return; }                                              /* not one of our pointers */
    if (b->magic == MAGIC_FREE) { errors++; return; }                          /* double free detected */
    b->magic = MAGIC_FREE;
    Block *n = next_block(b);
    if (n && n->magic == MAGIC_FREE) {                                         /* coalesce with next */
        b->size += n->size;
        Block *nn = next_block(b);
        if (nn) nn->prev_size = b->size;
    }
    Block *pr = prev_block(b);
    if (pr && pr->magic == MAGIC_FREE) {                                       /* coalesce with previous */
        pr->size += b->size;
        Block *nn = next_block(pr);
        if (nn) nn->prev_size = pr->size;
    }
}

void *my_calloc(size_t n, size_t size)
{
    if (size != 0 && n > SIZE_MAX / size) return NULL;
    void *p = my_malloc(n * size);
    if (p) memset(p, 0, n * size);
    return p;
}

void *my_realloc(void *p, size_t size)
{
    if (!p) return my_malloc(size);
    if (size == 0) { my_free(p); return NULL; }
    Block *b = header_of(p);
    if (!b || b->magic != MAGIC_USED) { errors++; return NULL; }
    size_t have = b->size - HDR;
    if (size <= have) return p;                                                /* shrinking keeps the block (simple policy) */
    Block *n = next_block(b);
    if (n && n->magic == MAGIC_FREE && b->size + n->size - HDR >= size) {      /* grow in place by absorbing the free neighbor */
        size_t need = HDR + round_up(size);
        size_t merged = b->size + n->size;
        if (merged >= need + HDR + ALIGN) {
            Block *rest = (Block *)((unsigned char *)b + need);
            rest->size = merged - need; rest->prev_size = need; rest->magic = MAGIC_FREE; rest->pad = 0;
            Block *after = next_block(rest);
            if (after) after->prev_size = rest->size;
            b->size = need;
        } else {
            b->size = merged;
            Block *after = next_block(b);
            if (after) after->prev_size = b->size;
        }
        return p;
    }
    void *q = my_malloc(size);
    if (!q) return NULL;                                                       /* old block stays valid, like realloc */
    memcpy(q, p, have);
    my_free(p);
    return q;
}

AllocStats alloc_stats(void)
{
    AllocStats s = {total, 0, 0, 0, 0};
    for (Block *b = (Block *)base; base && b; b = next_block(b)) {
        if (b->magic == MAGIC_USED) { s.blocks_in_use++; s.bytes_in_use += b->size - HDR; }
        else { s.free_blocks++; if (b->size - HDR > s.largest_free) s.largest_free = b->size - HDR; }
    }
    return s;
}

int alloc_check(void)
{
    size_t sum = 0, prev = 0; int prev_free = 0;
    for (Block *b = (Block *)base; base && b; b = next_block(b)) {
        if ((b->magic != MAGIC_USED && b->magic != MAGIC_FREE) || b->size < HDR || b->size % ALIGN) return 1;
        if (b->prev_size != prev) return 2;
        if (b->magic == MAGIC_FREE && prev_free) return 3;                     /* two adjacent free blocks = missed coalescing */
        prev_free = b->magic == MAGIC_FREE; prev = b->size; sum += b->size;
    }
    return sum == total ? 0 : 4;
}
unsigned alloc_errors(void) { return errors; }
