#include "queue.h"
#include <stdlib.h>

int queue_init(Queue *q, size_t cap)
{
    q->head = q->count = 0; q->cap = cap;
    q->data = cap ? malloc(cap * sizeof *q->data) : NULL;
    return cap && q->data;
}
int queue_enqueue(Queue *q, int v) { if (q->count == q->cap) return 0; q->data[(q->head + q->count) % q->cap] = v; q->count++; return 1; }
int queue_dequeue(Queue *q, int *out) { if (!q->count) return 0; *out = q->data[q->head]; q->head = (q->head + 1) % q->cap; q->count--; return 1; }
int queue_is_empty(const Queue *q) { return q->count == 0; }
void queue_destroy(Queue *q) { free(q->data); q->data = NULL; q->head = q->count = q->cap = 0; }
