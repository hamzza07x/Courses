#include "list.h"
#include <stdio.h>
#include <stdlib.h>

void list_init(List *l) { l->head = l->tail = NULL; l->size = 0; }

static Node *new_node(int v, Node *next) { Node *n = malloc(sizeof *n); if (n) { n->value = v; n->next = next; } return n; }

int list_push_front(List *l, int v)
{
    Node *n = new_node(v, l->head);
    if (!n) return 0;
    l->head = n; if (!l->tail) l->tail = n; l->size++;
    return 1;
}
int list_push_back(List *l, int v)
{
    Node *n = new_node(v, NULL);
    if (!n) return 0;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n; l->size++;
    return 1;
}
int list_insert_after(List *l, Node *pos, int v)
{
    if (!pos) return list_push_front(l, v);
    Node *n = new_node(v, pos->next);
    if (!n) return 0;
    pos->next = n; if (l->tail == pos) l->tail = n; l->size++;
    return 1;
}
int list_pop_front(List *l, int *out)
{
    if (!l->head) return 0;
    Node *n = l->head; *out = n->value; l->head = n->next;
    if (!l->head) l->tail = NULL;
    free(n); l->size--;
    return 1;
}
int list_remove_value(List *l, int v)
{
    Node *prev = NULL;
    for (Node *c = l->head; c; prev = c, c = c->next) {
        if (c->value != v) continue;
        if (prev) prev->next = c->next; else l->head = c->next;
        if (l->tail == c) l->tail = prev;
        free(c); l->size--;
        return 1;
    }
    return 0;
}
Node *list_find(const List *l, int v) { for (Node *c = l->head; c; c = c->next) if (c->value == v) return c; return NULL; }
void list_reverse(List *l)
{
    Node *prev = NULL, *cur = l->head;
    l->tail = l->head;
    while (cur) { Node *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    l->head = prev;
}
static Node *merge(Node *a, Node *b)
{
    Node dummy = {0, NULL}, *t = &dummy;
    while (a && b) { if (a->value <= b->value) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; }
    t->next = a ? a : b;
    return dummy.next;
}
static Node *msort(Node *h)
{
    if (!h || !h->next) return h;
    Node *slow = h, *fast = h->next;                          /* find the middle */
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    Node *second = slow->next; slow->next = NULL;
    return merge(msort(h), msort(second));
}
void list_sort(List *l)
{
    l->head = msort(l->head);
    l->tail = l->head; while (l->tail && l->tail->next) l->tail = l->tail->next;
}
void list_print(const List *l)
{
    printf("[size=%zu] ", l->size);
    for (const Node *c = l->head; c; c = c->next) printf("%d -> ", c->value);
    printf("NULL\n");
}
void list_destroy(List *l) { Node *c = l->head; while (c) { Node *n = c->next; free(c); c = n; } list_init(l); }
