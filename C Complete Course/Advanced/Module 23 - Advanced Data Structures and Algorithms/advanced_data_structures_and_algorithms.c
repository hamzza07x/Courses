/*
 * Module 23 (1/3): advanced data structures                (C17)
 * AVL tree, left-leaning red-black tree, B-tree (min degree 2), trie,
 * open-addressing hash table (linear probing), advanced linked-list techniques.
 * The other two programs in this folder: graph_algorithms.c, sorting_searching_paradigms.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ======================= AVL tree (height-balanced BST) ================ */
typedef struct AVL { int key, h; struct AVL *l, *r; } AVL;
static int hgt(const AVL *n) { return n ? n->h : 0; }
static int mx(int a, int b) { return a > b ? a : b; }
static void upd(AVL *n) { n->h = 1 + mx(hgt(n->l), hgt(n->r)); }
static AVL *rot_right(AVL *y) { AVL *x = y->l; y->l = x->r; x->r = y; upd(y); upd(x); return x; }
static AVL *rot_left(AVL *x)  { AVL *y = x->r; x->r = y->l; y->l = x; upd(x); upd(y); return y; }
static AVL *avl_insert(AVL *n, int k)
{
    if (!n) { AVL *t = calloc(1, sizeof *t); if (!t) exit(EXIT_FAILURE); t->key = k; t->h = 1; return t; }
    if (k < n->key) n->l = avl_insert(n->l, k); else if (k > n->key) n->r = avl_insert(n->r, k); else return n;
    upd(n);
    int bal = hgt(n->l) - hgt(n->r);
    if (bal > 1  && k < n->l->key) return rot_right(n);                         /* left-left */
    if (bal < -1 && k > n->r->key) return rot_left(n);                          /* right-right */
    if (bal > 1  && k > n->l->key) { n->l = rot_left(n->l); return rot_right(n); }   /* left-right */
    if (bal < -1 && k < n->r->key) { n->r = rot_right(n->r); return rot_left(n); }   /* right-left */
    return n;
}
static void avl_inorder(const AVL *n) { if (n) { avl_inorder(n->l); printf("%d ", n->key); avl_inorder(n->r); } }
static void avl_free(AVL *n) { if (n) { avl_free(n->l); avl_free(n->r); free(n); } }

/* Plain BST for comparison: sorted input degenerates it. */
typedef struct BST { int key; struct BST *l, *r; } BST;
static BST *bst_ins(BST *n, int k) { if (!n) { BST *t = calloc(1, sizeof *t); if (!t) exit(EXIT_FAILURE); t->key = k; return t; } if (k < n->key) n->l = bst_ins(n->l, k); else if (k > n->key) n->r = bst_ins(n->r, k); return n; }
static int bst_h(const BST *n) { return n ? 1 + mx(bst_h(n->l), bst_h(n->r)) : 0; }
static void bst_free(BST *n) { if (n) { bst_free(n->l); bst_free(n->r); free(n); } }

/* ======================= Left-leaning red-black tree =================== */
typedef struct RB { int key; bool red; struct RB *l, *r; } RB;
static bool is_red(const RB *n) { return n && n->red; }
static RB *rb_rotl(RB *h) { RB *x = h->r; h->r = x->l; x->l = h; x->red = h->red; h->red = true; return x; }
static RB *rb_rotr(RB *h) { RB *x = h->l; h->l = x->r; x->r = h; x->red = h->red; h->red = true; return x; }
static void rb_flip(RB *h) { h->red = !h->red; h->l->red = !h->l->red; h->r->red = !h->r->red; }
static RB *rb_insert(RB *h, int k)
{
    if (!h) { RB *n = calloc(1, sizeof *n); if (!n) exit(EXIT_FAILURE); n->key = k; n->red = true; return n; }
    if (k < h->key) h->l = rb_insert(h->l, k); else if (k > h->key) h->r = rb_insert(h->r, k);
    if (is_red(h->r) && !is_red(h->l)) h = rb_rotl(h);                  /* fix right-leaning red link */
    if (is_red(h->l) && is_red(h->l->l)) h = rb_rotr(h);                /* fix two reds in a row */
    if (is_red(h->l) && is_red(h->r)) rb_flip(h);                       /* split a 4-node */
    return h;
}
static int rb_black_height(const RB *n)                                  /* returns -1 if the black-height rule is violated */
{
    if (!n) return 1;
    int l = rb_black_height(n->l), r = rb_black_height(n->r);
    if (l < 0 || r < 0 || l != r) return -1;
    return l + (n->red ? 0 : 1);
}
static int rb_h(const RB *n) { return n ? 1 + mx(rb_h(n->l), rb_h(n->r)) : 0; }
static void rb_free(RB *n) { if (n) { rb_free(n->l); rb_free(n->r); free(n); } }

/* ======================= B-tree (minimum degree t = 2) ================= */
#define T 2
typedef struct BNode { int n; int key[2 * T - 1]; struct BNode *c[2 * T]; bool leaf; } BNode;
static BNode *bnode(bool leaf) { BNode *x = calloc(1, sizeof *x); if (!x) exit(EXIT_FAILURE); x->leaf = leaf; return x; }
static void b_split_child(BNode *x, int i)                               /* split the full child x->c[i] */
{
    BNode *y = x->c[i], *z = bnode(y->leaf);
    z->n = T - 1;
    for (int j = 0; j < T - 1; j++) z->key[j] = y->key[j + T];
    if (!y->leaf) for (int j = 0; j < T; j++) z->c[j] = y->c[j + T];
    y->n = T - 1;
    for (int j = x->n; j >= i + 1; j--) x->c[j + 1] = x->c[j];
    x->c[i + 1] = z;
    for (int j = x->n - 1; j >= i; j--) x->key[j + 1] = x->key[j];
    x->key[i] = y->key[T - 1]; x->n++;
}
static void b_insert_nonfull(BNode *x, int k)
{
    int i = x->n - 1;
    if (x->leaf) { while (i >= 0 && k < x->key[i]) { x->key[i + 1] = x->key[i]; i--; } x->key[i + 1] = k; x->n++; return; }
    while (i >= 0 && k < x->key[i]) i--;
    i++;
    if (x->c[i]->n == 2 * T - 1) { b_split_child(x, i); if (k > x->key[i]) i++; }
    b_insert_nonfull(x->c[i], k);
}
static BNode *b_insert(BNode *root, int k)
{
    if (!root) { root = bnode(true); root->key[0] = k; root->n = 1; return root; }
    if (root->n == 2 * T - 1) { BNode *s = bnode(false); s->c[0] = root; b_split_child(s, 0); root = s; }
    b_insert_nonfull(root, k);
    return root;
}
static void b_print(const BNode *x, int depth)
{
    if (!x) return;
    printf("%*s[", depth * 4, "");
    for (int i = 0; i < x->n; i++) printf("%d%s", x->key[i], i + 1 < x->n ? " " : "");
    printf("]\n");
    if (!x->leaf) for (int i = 0; i <= x->n; i++) b_print(x->c[i], depth + 1);
}
static void b_free(BNode *x) { if (!x) return; if (!x->leaf) for (int i = 0; i <= x->n; i++) b_free(x->c[i]); free(x); }

/* ======================= Trie ========================================== */
typedef struct Trie { struct Trie *next[26]; bool end; } Trie;
static Trie *trie_new(void) { Trie *t = calloc(1, sizeof *t); if (!t) exit(EXIT_FAILURE); return t; }
static void trie_insert(Trie *t, const char *w) { for (; *w; w++) { int c = *w - 'a'; if (!t->next[c]) t->next[c] = trie_new(); t = t->next[c]; } t->end = true; }
static const Trie *trie_walk(const Trie *t, const char *s) { for (; *s && t; s++) t = t->next[*s - 'a']; return t; }
static void trie_collect(const Trie *t, char *buf, int len)
{
    if (t->end) { buf[len] = '\0'; printf("%s ", buf); }
    for (int c = 0; c < 26; c++) if (t->next[c]) { buf[len] = (char)('a' + c); trie_collect(t->next[c], buf, len + 1); }
}
static void trie_free(Trie *t) { if (!t) return; for (int c = 0; c < 26; c++) trie_free(t->next[c]); free(t); }

/* ======================= Open addressing hash table ==================== */
#define HSIZE 11
typedef struct { int key; int val; bool used; } Slot;
static unsigned hint(int k) { return (unsigned)k % HSIZE; }
static int ht_put(Slot *t, int k, int v)                                  /* linear probing; returns probe count, -1 if full */
{
    unsigned i = hint(k);
    for (int p = 1; p <= HSIZE; p++, i = (i + 1) % HSIZE)
        if (!t[i].used || t[i].key == k) { t[i] = (Slot){k, v, true}; return p; }
    return -1;
}
static int ht_find(const Slot *t, int k, int *v)
{
    unsigned i = hint(k);
    for (int p = 0; p < HSIZE && t[i].used; p++, i = (i + 1) % HSIZE) if (t[i].key == k) { *v = t[i].val; return 1; }
    return 0;
}

/* ======================= Advanced linked-list techniques =============== */
typedef struct LN { int v; struct LN *next; } LN;
static LN *ln_push(LN *h, int v) { LN *n = malloc(sizeof *n); if (!n) exit(EXIT_FAILURE); n->v = v; n->next = h; return n; }
static bool has_cycle(const LN *h) { const LN *s = h, *f = h; while (f && f->next) { s = s->next; f = f->next->next; if (s == f) return true; } return false; }   /* Floyd tortoise-hare */
static const LN *middle(const LN *h) { const LN *s = h, *f = h; while (f && f->next) { s = s->next; f = f->next->next; } return s; }
static LN *merge_sorted(LN *a, LN *b) { LN d = {0, NULL}, *t = &d; while (a && b) { if (a->v <= b->v) { t->next = a; a = a->next; } else { t->next = b; b = b->next; } t = t->next; } t->next = a ? a : b; return d.next; }

int main(void)
{
    printf("=== AVL tree vs plain BST on sorted input 1..15 ===\n");
    AVL *avl = NULL; BST *bst = NULL;
    for (int i = 1; i <= 15; i++) { avl = avl_insert(avl, i); bst = bst_ins(bst, i); }
    printf("AVL height = %d (balanced, log2(15) ~ 4), plain BST height = %d (degenerate list)\nAVL inorder: ", avl->h, bst_h(bst));
    avl_inorder(avl); printf("\n"); avl_free(avl); bst_free(bst);

    printf("\n=== left-leaning red-black tree, keys 1..31 inserted in order ===\n");
    RB *rb = NULL; for (int i = 1; i <= 31; i++) { rb = rb_insert(rb, i); rb->red = false; }
    printf("height = %d, black-height valid = %s, root is black, no right-leaning reds by construction\n", rb_h(rb), rb_black_height(rb) > 0 ? "yes" : "NO");
    printf("(red-black guarantees height <= 2*log2(n+1) = 10 for n = 31)\n"); rb_free(rb);

    printf("\n=== B-tree (min degree 2), keys 1..10 ===\n");
    BNode *bt = NULL; for (int i = 1; i <= 10; i++) bt = b_insert(bt, i);
    b_print(bt, 0); b_free(bt);

    printf("\n=== trie ===\n");
    Trie *t = trie_new(); const char *words[] = {"car", "card", "care", "cat", "dog", "do"};
    for (int i = 0; i < 6; i++) trie_insert(t, words[i]);
    const Trie *sub = trie_walk(t, "car"); char buf[32] = "car";
    printf("words with prefix 'car': "); if (sub) trie_collect(sub, buf, 3);
    printf("\nprefix 'cow' present? %s, word 'do' stored? %s\n", trie_walk(t, "cow") ? "yes" : "no", trie_walk(t, "do") && trie_walk(t, "do")->end ? "yes" : "no");
    trie_free(t);

    printf("\n=== open addressing (linear probing), table size %d ===\n", HSIZE);
    Slot tab[HSIZE] = {{0, 0, false}};
    int keys[] = {5, 16, 27, 38, 7};       /* 5, 16, 27, 38 all hash to slot 5: a collision cluster */
    for (int i = 0; i < 5; i++) printf("insert %2d needed %d probe(s)\n", keys[i], ht_put(tab, keys[i], keys[i] * 10));
    int v = 0;
    int f38 = ht_find(tab, 38, &v);
    printf("find 38 -> %s (value %d); ", f38 ? "found" : "missing", v);
    printf("find 49 -> %s\n", ht_find(tab, 49, &v) ? "found" : "missing");
    printf("collision resolution: chaining (Module 20) vs open addressing (probing: linear/quadratic/double hashing); keep load factor < ~0.7\n");

    printf("\n=== linked list techniques ===\n");
    LN *a = NULL, *b = NULL; for (int i = 9; i >= 1; i -= 2) a = ln_push(a, i); for (int i = 10; i >= 2; i -= 2) b = ln_push(b, i);
    printf("middle of 1,3,5,7,9 = %d\n", middle(a)->v);
    LN *m = merge_sorted(a, b); printf("merged sorted lists: "); for (const LN *p = m; p; p = p->next) printf("%d ", p->v);
    printf("\nhas_cycle before = %d; ", has_cycle(m));
    LN *last = m; while (last->next) last = last->next; last->next = m->next;   /* create a cycle */
    printf("after linking the tail back = %d\n", has_cycle(m));
    last->next = NULL; while (m) { LN *n = m->next; free(m); m = n; }
    return 0;
}
