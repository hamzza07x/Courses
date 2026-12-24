/* Test driver for the ds library: self-checking, prints a summary. Build: see README (or `make`). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"

static int failures, checks;
#define CHECK(c) do { checks++; if (!(c)) { failures++; printf("  FAIL line %d: %s\n", __LINE__, #c); } } while (0)

static int cmp_int(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (x > y) - (x < y); }
static int cmp_task(const void *a, const void *b) { return ((const int *)a)[0] - ((const int *)b)[0]; }
static int destroyed;
static void count_destroy(void *p) { destroyed++; free(p); }

static void test_vec(void)
{
    printf("Vec: ");
    Vec v; CHECK(vec_init(&v, sizeof(int)) == 0);
    for (int i = 0; i < 1000; i++) { int x = (i * 7919) % 1000; CHECK(vec_push(&v, &x) == 0); }
    CHECK(v.len == 1000);
    vec_sort(&v, cmp_int);
    int sorted = 1; for (size_t i = 1; i < v.len; i++) if (*(int *)vec_at(&v, i - 1) > *(int *)vec_at(&v, i)) sorted = 0;
    CHECK(sorted); CHECK(vec_at(&v, 1000) == NULL);
    int ten = -10; CHECK(vec_insert(&v, 0, &ten) == 0); CHECK(*(int *)vec_at(&v, 0) == -10 && v.len == 1001);
    CHECK(vec_remove(&v, 0) == 0 && v.len == 1000); CHECK(vec_remove(&v, 5000) != 0);
    int out; CHECK(vec_pop(&v, &out) == 0 && out == 999 && v.len == 999);
    vec_free(&v); printf("ok\n");
}
static void test_list(void)
{
    printf("List: ");
    List l; list_init(&l, count_destroy); destroyed = 0;
    ListNode *mid = NULL;
    for (int i = 0; i < 5; i++) { int *p = malloc(sizeof *p); *p = i; ListNode *n = (i % 2) ? list_push_front(&l, p) : list_push_back(&l, p); if (i == 2) mid = n; }
    CHECK(l.len == 5); CHECK(*(int *)l.head->item == 3 && *(int *)l.tail->item == 4);
    list_remove(&l, mid); CHECK(l.len == 4 && destroyed == 1);
    list_remove(&l, l.head); list_remove(&l, l.tail); CHECK(l.len == 2 && l.head->prev == NULL && l.tail->next == NULL);
    list_free(&l); CHECK(l.len == 0 && destroyed == 5); printf("ok\n");
}
static void test_map(void)
{
    printf("Map: ");
    Map m; CHECK(map_init(&m, count_destroy) == 0); destroyed = 0;
    char key[32];
    for (int i = 0; i < 5000; i++) { snprintf(key, sizeof key, "key-%d", i); int *v = malloc(sizeof *v); *v = i; CHECK(map_put(&m, key, v) == 0); }
    CHECK(m.len == 5000);
    int all = 1; for (int i = 0; i < 5000; i++) { snprintf(key, sizeof key, "key-%d", i); int *v = map_get(&m, key); if (!v || *v != i) all = 0; }
    CHECK(all); CHECK(map_get(&m, "nope") == NULL);
    for (int i = 0; i < 5000; i += 2) { snprintf(key, sizeof key, "key-%d", i); CHECK(map_remove(&m, key) == 1); }
    CHECK(m.len == 2500 && map_remove(&m, "key-0") == 0);
    int still = 1; for (int i = 1; i < 5000; i += 2) { snprintf(key, sizeof key, "key-%d", i); if (!map_get(&m, key)) still = 0; }
    CHECK(still);                                                                          /* tombstones must not break lookups */
    int *r = malloc(sizeof *r); *r = 42; CHECK(map_put(&m, "key-1", r) == 0);               /* replace: old value destroyed */
    CHECK(*(int *)map_get(&m, "key-1") == 42);
    for (int i = 0; i < 3000; i++) { snprintf(key, sizeof key, "churn-%d", i); int *v = malloc(sizeof *v); *v = i; map_put(&m, key, v); map_remove(&m, key); }   /* heavy churn: tombstone cleanup via resize */
    CHECK(m.len == 2500);
    map_free(&m);
    CHECK(destroyed == 8001);                                                              /* 2500 removed + 1 replaced + 3000 churn + 2500 freed with the map */
    printf("ok\n");
}
static void test_heap_ring_sb(void)
{
    printf("Heap/Ring/StrBuf: ");
    Heap h; heap_init(&h, cmp_task);
    int tasks[6][2] = {{5, 0}, {1, 1}, {4, 2}, {2, 3}, {3, 4}, {0, 5}};
    for (int i = 0; i < 6; i++) CHECK(heap_push(&h, tasks[i]) == 0);
    int last = -1, ordered = 1; void *t;
    while ((t = heap_pop(&h)) != NULL) { int pr = ((int *)t)[0]; if (pr < last) ordered = 0; last = pr; }
    CHECK(ordered && heap_peek(&h) == NULL); heap_free(&h);

    Ring r; CHECK(ring_init(&r, sizeof(int), 3) == 0);
    int a = 1, b = 2, c = 3, d = 4, o;
    CHECK(ring_push(&r, &a) == 0 && ring_push(&r, &b) == 0 && ring_push(&r, &c) == 0 && ring_push(&r, &d) == 1);
    CHECK(ring_pop(&r, &o) == 0 && o == 1); CHECK(ring_push(&r, &d) == 0);
    CHECK(ring_pop(&r, &o) == 0 && o == 2 && ring_pop(&r, &o) == 0 && o == 3 && ring_pop(&r, &o) == 0 && o == 4 && ring_pop(&r, &o) == 1);
    ring_free(&r);

    StrBuf s; CHECK(sb_init(&s) == 0);
    for (int i = 0; i < 200; i++) CHECK(sb_appendf(&s, "[%03d]", i) == 0);
    CHECK(sb_append(&s, "end") == 0 && s.len == 200 * 5 + 3 && strcmp(s.data + s.len - 8, "[199]end") == 0);
    sb_free(&s); printf("ok\n");
}

int main(void)
{
    puts("ds library self-test");
    test_vec(); test_list(); test_map(); test_heap_ring_sb();
    printf("%d checks, %d failure(s)\n", checks, failures);
    return failures ? 1 : 0;
}
