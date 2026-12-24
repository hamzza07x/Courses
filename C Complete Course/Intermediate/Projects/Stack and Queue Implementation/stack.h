#ifndef STACK_H
#define STACK_H
#include <stddef.h>
/* Dynamic array stack of ints (grows by doubling). */
typedef struct { int *data; size_t size, cap; } Stack;
int  stack_init(Stack *s, size_t cap);
int  stack_push(Stack *s, int v);
int  stack_pop(Stack *s, int *out);
int  stack_peek(const Stack *s, int *out);
void stack_destroy(Stack *s);
#endif
