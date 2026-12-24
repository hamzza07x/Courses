#ifndef DS_H
#define DS_H
/* ds: a small generic data-structure library in portable C17.
 * Conventions: functions return 0 on success and non-zero on failure (usually allocation failure or bad argument);
 * containers COPY element bytes (Vec, Ring) or store caller-owned pointers (List, Map, Heap: see each type);
 * every *_init has a matching *_free; no function is thread-safe. */
#include <stddef.h>

#if defined(__GNUC__)
#  define DS_PRINTF(fmt_idx, arg_idx) __attribute__((format(printf, fmt_idx, arg_idx)))   /* GCC/Clang extension: format checking */
#else
#  define DS_PRINTF(fmt_idx, arg_idx)
#endif

/* ---------------- Vec: dynamic array of fixed-size elements (copies bytes) -------------- */
typedef struct { void *data; size_t elem, len, cap; } Vec;
int    vec_init(Vec *v, size_t elem_size);
int    vec_push(Vec *v, const void *elem);
int    vec_pop(Vec *v, void *out);                    /* out may be NULL */
void  *vec_at(const Vec *v, size_t i);                /* NULL if out of range */
int    vec_insert(Vec *v, size_t i, const void *elem);
int    vec_remove(Vec *v, size_t i);
void   vec_sort(Vec *v, int (*cmp)(const void *, const void *));
void   vec_free(Vec *v);

/* ---------------- List: doubly linked list of caller-owned pointers ---------------------- */
typedef struct ListNode { void *item; struct ListNode *prev, *next; } ListNode;
typedef struct { ListNode *head, *tail; size_t len; void (*destroy)(void *); } List;   /* destroy may be NULL */
void       list_init(List *l, void (*destroy)(void *));
ListNode  *list_push_back(List *l, void *item);
ListNode  *list_push_front(List *l, void *item);
void       list_remove(List *l, ListNode *n);         /* O(1); calls destroy on the item */
void       list_free(List *l);

/* ---------------- Map: string keys -> caller-owned void* values (open addressing, auto-resize) */
typedef struct { char *key; void *value; int state; } MapSlot;     /* state: 0 empty, 1 used, 2 deleted (tombstone) */
typedef struct { MapSlot *slots; size_t cap, len, tombstones; void (*destroy)(void *); } Map;
int    map_init(Map *m, void (*destroy_value)(void *));
int    map_put(Map *m, const char *key, void *value);          /* replaces (and destroys) an existing value */
void  *map_get(const Map *m, const char *key);                 /* NULL if missing */
int    map_remove(Map *m, const char *key);                    /* 1 if removed */
void   map_free(Map *m);

/* ---------------- Heap: binary heap of caller-owned pointers (min by comparator) ---------- */
typedef struct { void **items; size_t len, cap; int (*cmp)(const void *, const void *); } Heap;
int    heap_init(Heap *h, int (*cmp)(const void *, const void *));
int    heap_push(Heap *h, void *item);
void  *heap_pop(Heap *h);                                      /* NULL if empty */
void  *heap_peek(const Heap *h);
void   heap_free(Heap *h);

/* ---------------- Ring: fixed-capacity circular byte-element queue ------------------------ */
typedef struct { unsigned char *data; size_t elem, cap, head, len; } Ring;
int    ring_init(Ring *r, size_t elem_size, size_t capacity);
int    ring_push(Ring *r, const void *elem);                   /* 1 if full (nothing stored), 0 on success */
int    ring_pop(Ring *r, void *out);                           /* 1 if empty */
void   ring_free(Ring *r);

/* ---------------- StrBuf: growable string builder ----------------------------------------- */
typedef struct { char *data; size_t len, cap; } StrBuf;
int    sb_init(StrBuf *s);
int    sb_append(StrBuf *s, const char *text);
int    sb_appendf(StrBuf *s, const char *fmt, ...) DS_PRINTF(2, 3);
void   sb_free(StrBuf *s);
#endif
