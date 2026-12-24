/* Linked List Implementation: demo driver with self-checks. Build with list.c. */
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

#define CHECK(cond) do { if (!(cond)) { fprintf(stderr, "CHECK FAILED line %d: %s\n", __LINE__, #cond); exit(EXIT_FAILURE); } } while (0)

int main(void)
{
    List l; list_init(&l);
    for (int i = 1; i <= 5; i++) CHECK(list_push_back(&l, i * 10));
    CHECK(list_push_front(&l, 5));
    printf("after push_back x5 and push_front: "); list_print(&l);
    Node *n = list_find(&l, 30);
    CHECK(n != NULL && list_insert_after(&l, n, 35));
    printf("insert 35 after 30:                "); list_print(&l);
    CHECK(list_remove_value(&l, 50) && !list_remove_value(&l, 999));
    printf("remove 50 (and 999 not found):     "); list_print(&l);
    list_reverse(&l);
    printf("reversed:                          "); list_print(&l);
    list_sort(&l);
    printf("sorted (merge sort):               "); list_print(&l);
    CHECK(l.tail && l.tail->value == 40);
    int v; CHECK(list_pop_front(&l, &v) && v == 5);
    printf("pop_front returned %d:              ", v); list_print(&l);
    list_destroy(&l);
    CHECK(l.size == 0 && l.head == NULL && !list_pop_front(&l, &v));
    puts("all checks passed; list destroyed.");
    return 0;
}
