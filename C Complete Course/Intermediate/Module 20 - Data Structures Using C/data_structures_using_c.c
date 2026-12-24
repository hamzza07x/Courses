/*
 * Module 20: Data Structures Using C                (C17)
 * One compact, fully working implementation of the classic structures:
 * ADT-style interfaces, singly/doubly/circular lists, stacks (array and
 * linked), queues (linked, circular array), priority queue (binary heap),
 * deque, BST with traversals, min-heap, hash table (chaining), graph
 * (adjacency list) with BFS and DFS. Complexity notes are in comments.
 * Test: gcc -std=c17 -g -fsanitize=address,undefined data_structures_using_c.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ======================= Singly linked list ============================ */
typedef struct SNode { int val; struct SNode *next; } SNode;
static SNode *s_push_front(SNode *h, int v) { SNode *n = malloc(sizeof *n); if (!n) exit(EXIT_FAILURE); n->val = v; n->next = h; return n; }   /* O(1) */
static SNode *s_reverse(SNode *h) { SNode *prev = NULL; while (h) { SNode *nx = h->next; h->next = prev; prev = h; h = nx; } return prev; } /* O(n) */
static SNode *s_remove(SNode *h, int v) {                      /* O(n): delete first node with value v */
    SNode **pp = &h;                                           /* pointer-to-pointer avoids special-casing the head */
    while (*pp && (*pp)->val != v) pp = &(*pp)->next;
    if (*pp) { SNode *dead = *pp; *pp = dead->next; free(dead); }
    return h;
}
static void s_print(const SNode *h) { for (; h; h = h->next) printf("%d -> ", h->val); printf("NULL\n"); }
static void s_free(SNode *h) { while (h) { SNode *n = h->next; free(h); h = n; } }

/* ======================= Doubly linked list ============================ */
typedef struct DNode { int val; struct DNode *prev, *next; } DNode;
typedef struct { DNode *head, *tail; size_t size; } DList;
static void d_push_back(DList *l, int v) {
    DNode *n = malloc(sizeof *n); if (!n) exit(EXIT_FAILURE);
    n->val = v; n->next = NULL; n->prev = l->tail;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n; l->size++;
}
static void d_print_both(const DList *l) {
    printf("forward: "); for (const DNode *n = l->head; n; n = n->next) printf("%d ", n->val);
    printf("| backward: "); for (const DNode *n = l->tail; n; n = n->prev) printf("%d ", n->val); printf("\n");
}
static void d_free(DList *l) { DNode *n = l->head; while (n) { DNode *nx = n->next; free(n); n = nx; } l->head = l->tail = NULL; l->size = 0; }

/* ======================= Circular linked list ========================== */
typedef struct CNode { int val; struct CNode *next; } CNode;
static CNode *c_append(CNode *tail, int v) {                   /* keep a pointer to the TAIL: head is tail->next */
    CNode *n = malloc(sizeof *n); if (!n) exit(EXIT_FAILURE);
    n->val = v;
    if (!tail) { n->next = n; return n; }
    n->next = tail->next; tail->next = n; return n;
}
static void c_print_rounds(CNode *tail, int steps) {           /* Josephus-style walk: wraps around forever */
    CNode *cur = tail->next;
    for (int i = 0; i < steps; i++, cur = cur->next) printf("%d ", cur->val);
    printf("(wraps around)\n");
}
static void c_free(CNode *tail) { if (!tail) return; CNode *cur = tail->next; tail->next = NULL; while (cur) { CNode *n = cur->next; free(cur); cur = n; } }

/* ======================= Stack: array and linked ======================= */
#define STACK_CAP 8
typedef struct { int data[STACK_CAP]; int top; } ArrayStack;                  /* O(1) push/pop, fixed capacity */
static int as_push(ArrayStack *s, int v) { if (s->top == STACK_CAP) return 0; s->data[s->top++] = v; return 1; }
static int as_pop(ArrayStack *s, int *out) { if (s->top == 0) return 0; *out = s->data[--s->top]; return 1; }
static SNode *ls_push(SNode *top, int v) { return s_push_front(top, v); }       /* linked stack = push at head */
static SNode *ls_pop(SNode *top, int *out) { *out = top->val; SNode *n = top->next; free(top); return n; }

static int balanced(const char *expr)                                          /* classic stack application */
{
    char st[64]; int top = 0;
    for (; *expr; expr++) {
        if (strchr("([{", *expr)) { if (top == 64) return 0; st[top++] = *expr; }
        else if (strchr(")]}", *expr)) {
            if (top == 0) return 0;
            char o = st[--top];
            if ((*expr == ')' && o != '(') || (*expr == ']' && o != '[') || (*expr == '}' && o != '{')) return 0;
        }
    }
    return top == 0;
}

/* ======================= Queue: circular array ========================= */
#define QCAP 4
typedef struct { int data[QCAP]; int head, count; } CircQueue;
static int cq_enqueue(CircQueue *q, int v) { if (q->count == QCAP) return 0; q->data[(q->head + q->count) % QCAP] = v; q->count++; return 1; }
static int cq_dequeue(CircQueue *q, int *out) { if (q->count == 0) return 0; *out = q->data[q->head]; q->head = (q->head + 1) % QCAP; q->count--; return 1; }

/* ======================= Deque (double-ended, circular array) ========== */
typedef struct { int data[QCAP]; int head, count; } Deque;
static int dq_push_front(Deque *d, int v) { if (d->count == QCAP) return 0; d->head = (d->head + QCAP - 1) % QCAP; d->data[d->head] = v; d->count++; return 1; }
static int dq_push_back(Deque *d, int v) { if (d->count == QCAP) return 0; d->data[(d->head + d->count) % QCAP] = v; d->count++; return 1; }
static int dq_pop_front(Deque *d, int *o) { if (!d->count) return 0; *o = d->data[d->head]; d->head = (d->head + 1) % QCAP; d->count--; return 1; }
static int dq_pop_back(Deque *d, int *o) { if (!d->count) return 0; *o = d->data[(d->head + d->count - 1) % QCAP]; d->count--; return 1; }

/* ======================= Binary min-heap = priority queue ============== */
#define HCAP 16
typedef struct { int a[HCAP]; int n; } MinHeap;
static void h_swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }
static int h_insert(MinHeap *h, int v) {                                  /* O(log n) */
    if (h->n == HCAP) return 0;
    int i = h->n++; h->a[i] = v;
    while (i > 0 && h->a[(i - 1) / 2] > h->a[i]) { h_swap(&h->a[(i - 1) / 2], &h->a[i]); i = (i - 1) / 2; }
    return 1;
}
static int h_extract_min(MinHeap *h, int *out) {                          /* O(log n) */
    if (h->n == 0) return 0;
    *out = h->a[0]; h->a[0] = h->a[--h->n];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < h->n && h->a[l] < h->a[m]) m = l;
        if (r < h->n && h->a[r] < h->a[m]) m = r;
        if (m == i) break;
        h_swap(&h->a[i], &h->a[m]); i = m;
    }
    return 1;
}

/* ======================= Binary search tree ============================ */
typedef struct TNode { int key; struct TNode *left, *right; } TNode;
static TNode *bst_insert(TNode *r, int k) {                               /* O(h): O(log n) balanced, O(n) degenerate */
    if (!r) { TNode *n = calloc(1, sizeof *n); if (!n) exit(EXIT_FAILURE); n->key = k; return n; }
    if (k < r->key) r->left = bst_insert(r->left, k); else if (k > r->key) r->right = bst_insert(r->right, k);
    return r;
}
static int bst_contains(const TNode *r, int k) { while (r) { if (k == r->key) return 1; r = k < r->key ? r->left : r->right; } return 0; }
static void inorder(const TNode *r)   { if (r) { inorder(r->left);  printf("%d ", r->key); inorder(r->right); } }
static void preorder(const TNode *r)  { if (r) { printf("%d ", r->key); preorder(r->left); preorder(r->right); } }
static void postorder(const TNode *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->key); } }
static int height(const TNode *r) { if (!r) return 0; int l = height(r->left), rr = height(r->right); return 1 + (l > rr ? l : rr); }
static void bst_free(TNode *r) { if (r) { bst_free(r->left); bst_free(r->right); free(r); } }

/* ======================= Hash table (separate chaining) ================ */
#define BUCKETS 7
typedef struct Entry { char key[16]; int value; struct Entry *next; } Entry;
typedef struct { Entry *b[BUCKETS]; } HashTable;
static unsigned hash_str(const char *s) { unsigned h = 5381; while (*s) h = h * 33 + (unsigned char)*s++; return h % BUCKETS; }   /* djb2 */
static void ht_put(HashTable *t, const char *k, int v) {                  /* average O(1) */
    unsigned i = hash_str(k);
    for (Entry *e = t->b[i]; e; e = e->next) if (strcmp(e->key, k) == 0) { e->value = v; return; }
    Entry *e = malloc(sizeof *e); if (!e) exit(EXIT_FAILURE);
    snprintf(e->key, sizeof e->key, "%s", k); e->value = v; e->next = t->b[i]; t->b[i] = e;
}
static int ht_get(const HashTable *t, const char *k, int *out) {
    for (const Entry *e = t->b[hash_str(k)]; e; e = e->next) if (strcmp(e->key, k) == 0) { *out = e->value; return 1; }
    return 0;
}
static int ht_longest_chain(const HashTable *t) { int best = 0; for (int i = 0; i < BUCKETS; i++) { int c = 0; for (const Entry *e = t->b[i]; e; e = e->next) c++; if (c > best) best = c; } return best; }
static void ht_free(HashTable *t) { for (int i = 0; i < BUCKETS; i++) { Entry *e = t->b[i]; while (e) { Entry *n = e->next; free(e); e = n; } t->b[i] = NULL; } }

/* ======================= Graph: adjacency list, BFS, DFS =============== */
#define V 6
typedef struct GNode { int to; struct GNode *next; } GNode;
static GNode *adj[V];
static void add_edge(int a, int b) {                                      /* undirected */
    GNode *x = malloc(sizeof *x), *y = malloc(sizeof *y);
    if (!x || !y) exit(EXIT_FAILURE);
    x->to = b; x->next = adj[a]; adj[a] = x;
    y->to = a; y->next = adj[b]; adj[b] = y;
}
static void bfs(int start) {                                              /* O(V+E), queue-based, shortest paths in edges */
    int seen[V] = {0}, q[V], h = 0, t = 0;
    q[t++] = start; seen[start] = 1;
    while (h < t) {
        int u = q[h++]; printf("%d ", u);
        for (GNode *g = adj[u]; g; g = g->next) if (!seen[g->to]) { seen[g->to] = 1; q[t++] = g->to; }
    }
    printf("\n");
}
static void dfs_visit(int u, int *seen) {                                 /* O(V+E), recursion (= implicit stack) */
    seen[u] = 1; printf("%d ", u);
    for (GNode *g = adj[u]; g; g = g->next) if (!seen[g->to]) dfs_visit(g->to, seen);
}
static void graph_free(void) { for (int i = 0; i < V; i++) { GNode *g = adj[i]; while (g) { GNode *n = g->next; free(g); g = n; } adj[i] = NULL; } }

int main(void)
{
    printf("=== ADT idea ===\nAn abstract data type defines operations (push, pop, enqueue...) and their behavior, not the layout; the structs below are implementations.\n");
    printf("\n=== complexity (Big O) cheat-sheet ===\n");
    printf("array access O(1) | search unsorted O(n) | binary search O(log n) | list insert-front O(1), search O(n)\n");
    printf("stack/queue push-pop O(1) | heap insert/extract O(log n) | BST O(log n) avg, O(n) worst | hash avg O(1), worst O(n)\n");
    printf("space: each structure above is O(n) for n elements\n");

    printf("\n=== singly linked list ===\n");
    SNode *l = NULL; for (int i = 1; i <= 5; i++) l = s_push_front(l, i * 10);
    s_print(l); l = s_reverse(l); printf("reversed: "); s_print(l); l = s_remove(l, 30); printf("remove 30: "); s_print(l); s_free(l);

    printf("\n=== doubly linked list ===\n");
    DList dl = {NULL, NULL, 0}; for (int i = 1; i <= 4; i++) d_push_back(&dl, i);
    d_print_both(&dl); d_free(&dl);

    printf("\n=== circular linked list ===\n");
    CNode *ct = NULL; for (int i = 1; i <= 4; i++) ct = c_append(ct, i);
    printf("walk 10 steps over 4 nodes: "); c_print_rounds(ct, 10); c_free(ct);

    printf("\n=== stack (array and linked) ===\n");
    ArrayStack as = {{0}, 0}; int v;
    for (int i = 1; i <= 3; i++) as_push(&as, i);
    printf("array stack pops: "); while (as_pop(&as, &v)) printf("%d ", v);
    SNode *ls = NULL; for (int i = 1; i <= 3; i++) ls = ls_push(ls, i * 100);
    printf("| linked stack pops: "); while (ls) { ls = ls_pop(ls, &v); printf("%d ", v); }
    printf("\nbalanced(\"{[()]}\")=%d balanced(\"([)]\")=%d\n", balanced("{[()]}"), balanced("([)]"));

    printf("\n=== circular queue ===\n");
    CircQueue q = {{0}, 0, 0};
    for (int i = 1; i <= 5; i++) printf("enqueue %d: %s  ", i, cq_enqueue(&q, i) ? "ok" : "FULL");
    cq_dequeue(&q, &v); cq_dequeue(&q, &v); cq_enqueue(&q, 99);
    printf("\nafter 2 dequeues + enqueue 99 (wrap-around): ");
    while (cq_dequeue(&q, &v)) printf("%d ", v);
    printf("\n");

    printf("\n=== deque ===\n");
    Deque dq = {{0}, 0, 0};
    dq_push_back(&dq, 2); dq_push_back(&dq, 3); dq_push_front(&dq, 1); dq_push_front(&dq, 0);
    int f, b; dq_pop_front(&dq, &f); dq_pop_back(&dq, &b);
    printf("popped front=%d back=%d, remaining count=%d\n", f, b, dq.count);

    printf("\n=== priority queue (min-heap) ===\n");
    MinHeap h = {{0}, 0}; int prios[] = {42, 7, 19, 3, 25, 11};
    for (size_t i = 0; i < 6; i++) h_insert(&h, prios[i]);
    printf("extract order (ascending): "); while (h_extract_min(&h, &v)) printf("%d ", v);
    printf("\n(a heap is a complete binary tree in an array: parent(i)=(i-1)/2, children 2i+1 and 2i+2)\n");

    printf("\n=== binary search tree ===\n");
    TNode *root = NULL; int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (size_t i = 0; i < 7; i++) root = bst_insert(root, keys[i]);
    printf("inorder  : "); inorder(root); printf("(sorted!)\npreorder : "); preorder(root);
    printf("\npostorder: "); postorder(root);
    printf("\nheight=%d contains(60)=%d contains(65)=%d\n", height(root), bst_contains(root, 60), bst_contains(root, 65));
    bst_free(root);

    printf("\n=== hash table ===\n");
    HashTable ht = {{NULL}};
    const char *names[] = {"alice", "bob", "carol", "dave", "erin", "frank", "grace", "heidi"};
    for (int i = 0; i < 8; i++) ht_put(&ht, names[i], (i + 1) * 11);
    ht_put(&ht, "bob", 999);                                  /* update existing key */
    int val, bob = -1, carol = -1;
    if (ht_get(&ht, "bob", &val)) bob = val;                  /* separate statements: no shared-variable ordering issues */
    if (ht_get(&ht, "carol", &val)) carol = val;
    int zed_found = ht_get(&ht, "zed", &val);
    printf("bob=%d, carol=%d, zed %s; longest chain with %d buckets = %d (collisions handled by chaining)\n",
           bob, carol, zed_found ? "found" : "missing", BUCKETS, ht_longest_chain(&ht));
    ht_free(&ht);

    printf("\n=== graph: adjacency list, BFS, DFS ===\n");
    add_edge(0, 1); add_edge(0, 2); add_edge(1, 3); add_edge(2, 4); add_edge(3, 5); add_edge(4, 5);
    printf("BFS from 0: "); bfs(0);
    int seen[V] = {0}; printf("DFS from 0: "); dfs_visit(0, seen); printf("\n");
    printf("matrix vs list: matrix O(V^2) space, O(1) edge test; list O(V+E) space, better for sparse graphs\n");
    graph_free();
    return 0;
}
