#ifndef QUEUE_H
#define QUEUE_H
#include <stddef.h>
/* Circular-buffer queue of ints with a fixed capacity chosen at init. */
typedef struct { int *data; size_t head, count, cap; } Queue;
int  queue_init(Queue *q, size_t cap);
int  queue_enqueue(Queue *q, int v);      /* 0 if full */
int  queue_dequeue(Queue *q, int *out);   /* 0 if empty */
int  queue_is_empty(const Queue *q);
void queue_destroy(Queue *q);
#endif
