#include "ds.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===================== Vec ===================== */
int vec_init(Vec *v, size_t elem_size) { if (!v || elem_size == 0) return 1; v->data = NULL; v->elem = elem_size; v->len = v->cap = 0; return 0; }
static int vec_reserve(Vec *v, size_t want)
{
    if (want <= v->cap) return 0;
    size_t nc = v->cap ? v->cap : 4; while (nc < want) { if (nc > SIZE_MAX / 2) return 1; nc *= 2; }
    if (nc > SIZE_MAX / v->elem) return 1;
    void *t = realloc(v->data, nc * v->elem);
    if (!t) return 1;
    v->data = t; v->cap = nc; return 0;
}
int vec_push(Vec *v, const void *e) { if (vec_reserve(v, v->len + 1)) return 1; memcpy((char *)v->data + v->len * v->elem, e, v->elem); v->len++; return 0; }
int vec_pop(Vec *v, void *out) { if (!v->len) return 1; v->len--; if (out) memcpy(out, (char *)v->data + v->len * v->elem, v->elem); return 0; }
void *vec_at(const Vec *v, size_t i) { return i < v->len ? (char *)v->data + i * v->elem : NULL; }
int vec_insert(Vec *v, size_t i, const void *e)
{
    if (i > v->len || vec_reserve(v, v->len + 1)) return 1;
    char *p = v->data; memmove(p + (i + 1) * v->elem, p + i * v->elem, (v->len - i) * v->elem);
    memcpy(p + i * v->elem, e, v->elem); v->len++; return 0;
}
int vec_remove(Vec *v, size_t i)
{
    if (i >= v->len) return 1;
    char *p = v->data; memmove(p + i * v->elem, p + (i + 1) * v->elem, (v->len - i - 1) * v->elem); v->len--; return 0;
}
void vec_sort(Vec *v, int (*cmp)(const void *, const void *)) { if (v->len > 1) qsort(v->data, v->len, v->elem, cmp); }
void vec_free(Vec *v) { free(v->data); v->data = NULL; v->len = v->cap = 0; }

/* ===================== List ===================== */
void list_init(List *l, void (*destroy)(void *)) { l->head = l->tail = NULL; l->len = 0; l->destroy = destroy; }
ListNode *list_push_back(List *l, void *item)
{
    ListNode *n = malloc(sizeof *n); if (!n) return NULL;
    n->item = item; n->next = NULL; n->prev = l->tail;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n; l->len++; return n;
}
ListNode *list_push_front(List *l, void *item)
{
    ListNode *n = malloc(sizeof *n); if (!n) return NULL;
    n->item = item; n->prev = NULL; n->next = l->head;
    if (l->head) l->head->prev = n; else l->tail = n;
    l->head = n; l->len++; return n;
}
void list_remove(List *l, ListNode *n)
{
    if (n->prev) n->prev->next = n->next; else l->head = n->next;
    if (n->next) n->next->prev = n->prev; else l->tail = n->prev;
    if (l->destroy) l->destroy(n->item);
    free(n); l->len--;
}
void list_free(List *l) { while (l->head) list_remove(l, l->head); }

/* ===================== Map (linear probing, tombstones, load factor <= 0.7) ===================== */
static size_t hash_str(const char *s) { size_t h = 14695981039346656037ull; for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211ull; } return h; }   /* FNV-1a */
int map_init(Map *m, void (*destroy)(void *))
{
    m->cap = 16; m->len = m->tombstones = 0; m->destroy = destroy;
    m->slots = calloc(m->cap, sizeof *m->slots);
    return m->slots == NULL;
}
static MapSlot *map_find_slot(const Map *m, const char *key, int for_insert)
{
    size_t i = hash_str(key) & (m->cap - 1), first_free = (size_t)-1;                  /* cap is a power of two */
    for (size_t n = 0; n < m->cap; n++, i = (i + 1) & (m->cap - 1)) {
        MapSlot *s = &m->slots[i];
        if (s->state == 0) return for_insert && first_free != (size_t)-1 ? &m->slots[first_free] : s;
        if (s->state == 2) { if (first_free == (size_t)-1) first_free = i; continue; }
        if (strcmp(s->key, key) == 0) return s;
    }
    return first_free != (size_t)-1 ? &m->slots[first_free] : NULL;
}
static int map_resize(Map *m, size_t ncap)
{
    MapSlot *old = m->slots; size_t ocap = m->cap;
    MapSlot *fresh = calloc(ncap, sizeof *fresh); if (!fresh) return 1;
    m->slots = fresh; m->cap = ncap; m->len = m->tombstones = 0;
    for (size_t i = 0; i < ocap; i++) if (old[i].state == 1) { MapSlot *s = map_find_slot(m, old[i].key, 1); *s = old[i]; m->len++; }
    free(old); return 0;
}
int map_put(Map *m, const char *key, void *value)
{
    if ((m->len + m->tombstones + 1) * 10 > m->cap * 7 && map_resize(m, (m->len + 1) * 10 > m->cap * 5 ? m->cap * 2 : m->cap)) return 1;
    MapSlot *s = map_find_slot(m, key, 1); if (!s) return 1;
    if (s->state == 1) { if (m->destroy && s->value != value) m->destroy(s->value); s->value = value; return 0; }
    char *k = malloc(strlen(key) + 1); if (!k) return 1;
    strcpy(k, key);
    if (s->state == 2) m->tombstones--;
    s->key = k; s->value = value; s->state = 1; m->len++; return 0;
}
void *map_get(const Map *m, const char *key) { MapSlot *s = map_find_slot(m, key, 0); return s && s->state == 1 ? s->value : NULL; }
int map_remove(Map *m, const char *key)
{
    MapSlot *s = map_find_slot(m, key, 0);
    if (!s || s->state != 1) return 0;
    free(s->key); if (m->destroy) m->destroy(s->value);
    s->key = NULL; s->value = NULL; s->state = 2; m->len--; m->tombstones++; return 1;
}
void map_free(Map *m)
{
    for (size_t i = 0; i < m->cap; i++) if (m->slots[i].state == 1) { free(m->slots[i].key); if (m->destroy) m->destroy(m->slots[i].value); }
    free(m->slots); m->slots = NULL; m->cap = m->len = m->tombstones = 0;
}

/* ===================== Heap ===================== */
int heap_init(Heap *h, int (*cmp)(const void *, const void *)) { h->items = NULL; h->len = h->cap = 0; h->cmp = cmp; return 0; }
int heap_push(Heap *h, void *item)
{
    if (h->len == h->cap) { size_t nc = h->cap ? h->cap * 2 : 8; void **t = realloc(h->items, nc * sizeof *t); if (!t) return 1; h->items = t; h->cap = nc; }
    size_t i = h->len++; h->items[i] = item;
    while (i > 0 && h->cmp(h->items[i], h->items[(i - 1) / 2]) < 0) { void *t = h->items[i]; h->items[i] = h->items[(i - 1) / 2]; h->items[(i - 1) / 2] = t; i = (i - 1) / 2; }
    return 0;
}
void *heap_peek(const Heap *h) { return h->len ? h->items[0] : NULL; }
void *heap_pop(Heap *h)
{
    if (!h->len) return NULL;
    void *top = h->items[0]; h->items[0] = h->items[--h->len];
    size_t i = 0;
    for (;;) {
        size_t l = 2 * i + 1, r = l + 1, m = i;
        if (l < h->len && h->cmp(h->items[l], h->items[m]) < 0) m = l;
        if (r < h->len && h->cmp(h->items[r], h->items[m]) < 0) m = r;
        if (m == i) break;
        void *t = h->items[i]; h->items[i] = h->items[m]; h->items[m] = t; i = m;
    }
    return top;
}
void heap_free(Heap *h) { free(h->items); h->items = NULL; h->len = h->cap = 0; }

/* ===================== Ring ===================== */
int ring_init(Ring *r, size_t elem, size_t cap)
{
    if (elem == 0 || cap == 0 || cap > SIZE_MAX / elem) return 1;
    r->data = malloc(elem * cap); r->elem = elem; r->cap = cap; r->head = r->len = 0;
    return r->data == NULL;
}
int ring_push(Ring *r, const void *e) { if (r->len == r->cap) return 1; memcpy(r->data + ((r->head + r->len) % r->cap) * r->elem, e, r->elem); r->len++; return 0; }
int ring_pop(Ring *r, void *out) { if (!r->len) return 1; if (out) memcpy(out, r->data + r->head * r->elem, r->elem); r->head = (r->head + 1) % r->cap; r->len--; return 0; }
void ring_free(Ring *r) { free(r->data); r->data = NULL; r->len = r->cap = r->head = 0; }

/* ===================== StrBuf ===================== */
int sb_init(StrBuf *s) { s->cap = 32; s->len = 0; s->data = malloc(s->cap); if (!s->data) return 1; s->data[0] = '\0'; return 0; }
static int sb_reserve(StrBuf *s, size_t extra)
{
    if (extra > SIZE_MAX - s->len - 1) return 1;
    size_t need = s->len + extra + 1;
    if (need <= s->cap) return 0;
    size_t nc = s->cap; while (nc < need) nc *= 2;
    char *t = realloc(s->data, nc); if (!t) return 1;
    s->data = t; s->cap = nc; return 0;
}
int sb_append(StrBuf *s, const char *text) { size_t n = strlen(text); if (sb_reserve(s, n)) return 1; memcpy(s->data + s->len, text, n + 1); s->len += n; return 0; }
int sb_appendf(StrBuf *s, const char *fmt, ...)
{
    va_list ap, ap2; va_start(ap, fmt); va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap); va_end(ap);                                  /* first pass: how much room? */
    if (n < 0 || sb_reserve(s, (size_t)n)) { va_end(ap2); return 1; }
    vsnprintf(s->data + s->len, (size_t)n + 1, fmt, ap2); va_end(ap2);
    s->len += (size_t)n; return 0;
}
void sb_free(StrBuf *s) { free(s->data); s->data = NULL; s->len = s->cap = 0; }
