#include "stack.h"
#include <stdlib.h>

int stack_init(Stack *s, size_t cap)
{
    s->size = 0; s->cap = cap ? cap : 4;
    s->data = malloc(s->cap * sizeof *s->data);
    return s->data != NULL;
}
int stack_push(Stack *s, int v)
{
    if (s->size == s->cap) {
        int *t = realloc(s->data, s->cap * 2 * sizeof *t);
        if (!t) return 0;
        s->data = t; s->cap *= 2;
    }
    s->data[s->size++] = v;
    return 1;
}
int stack_pop(Stack *s, int *out) { if (!s->size) return 0; *out = s->data[--s->size]; return 1; }
int stack_peek(const Stack *s, int *out) { if (!s->size) return 0; *out = s->data[s->size - 1]; return 1; }
void stack_destroy(Stack *s) { free(s->data); s->data = NULL; s->size = s->cap = 0; }
