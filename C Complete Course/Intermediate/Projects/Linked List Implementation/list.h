#ifndef LIST_H
#define LIST_H
#include <stddef.h>

/* Opaque-ish singly linked list of ints with head and tail pointers.
 * Ownership: the list owns its nodes; call list_destroy exactly once. */
typedef struct Node { int value; struct Node *next; } Node;
typedef struct { Node *head, *tail; size_t size; } List;

void   list_init(List *l);
int    list_push_front(List *l, int v);          /* O(1); returns 0 on allocation failure */
int    list_push_back(List *l, int v);           /* O(1) thanks to the tail pointer */
int    list_insert_after(List *l, Node *pos, int v);
int    list_pop_front(List *l, int *out);        /* returns 0 if empty */
int    list_remove_value(List *l, int v);        /* removes first match; returns 1 if found */
Node  *list_find(const List *l, int v);
void   list_reverse(List *l);
void   list_sort(List *l);                       /* merge sort, O(n log n) */
void   list_print(const List *l);
void   list_destroy(List *l);
#endif
