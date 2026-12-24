/* Stack and Queue Implementation: driver. Shows both ADTs plus two classic applications:
 * 1) postfix expression evaluation with the stack, 2) round-robin scheduling with the queue. */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "stack.h"
#include "queue.h"

static int eval_postfix(const char *expr, int *result)      /* e.g. "3 4 + 2 *" => 14 */
{
    Stack s; int a, b;
    if (!stack_init(&s, 4)) return 0;
    for (const char *p = expr; *p; p++) {
        if (isspace((unsigned char)*p)) continue;
        if (isdigit((unsigned char)*p)) {
            int v = 0;
            while (isdigit((unsigned char)*p)) { v = v * 10 + (*p - '0'); p++; }
            p--;
            if (!stack_push(&s, v)) { stack_destroy(&s); return 0; }
        } else {
            if (!stack_pop(&s, &b) || !stack_pop(&s, &a)) { stack_destroy(&s); return 0; }
            int r;
            switch (*p) {
            case '+': r = a + b; break;
            case '-': r = a - b; break;
            case '*': r = a * b; break;
            case '/': if (b == 0) { stack_destroy(&s); return 0; } r = a / b; break;
            default: stack_destroy(&s); return 0;
            }
            stack_push(&s, r);
        }
    }
    int ok = stack_pop(&s, result) && s.size == 0;          /* exactly one value must remain */
    stack_destroy(&s);
    return ok;
}

int main(void)
{
    printf("=== Stack (LIFO) ===\n");
    Stack s; stack_init(&s, 2);
    for (int i = 1; i <= 6; i++) stack_push(&s, i * i);       /* forces growth past capacity 2 */
    int v; stack_peek(&s, &v); printf("peek = %d, size = %zu, capacity = %zu\npop order: ", v, s.size, s.cap);
    while (stack_pop(&s, &v)) printf("%d ", v);
    printf("\npop on empty stack returns %d (failure)\n", stack_pop(&s, &v));
    stack_destroy(&s);

    printf("\n=== Queue (FIFO, circular buffer) ===\n");
    Queue q; queue_init(&q, 3);
    for (int i = 1; i <= 4; i++) printf("enqueue %d -> %s\n", i, queue_enqueue(&q, i) ? "ok" : "full");
    queue_dequeue(&q, &v); printf("dequeued %d, enqueue 5 -> %s (wraps around)\n", v, queue_enqueue(&q, 5) ? "ok" : "full");
    printf("remaining in order: "); while (queue_dequeue(&q, &v)) printf("%d ", v);
    printf("\n"); queue_destroy(&q);

    printf("\n=== Application 1: postfix evaluation ===\n");
    const char *exprs[] = {"3 4 + 2 *", "10 2 8 * + 3 -", "5 0 /", "1 +"};
    for (int i = 0; i < 4; i++) { int r; if (eval_postfix(exprs[i], &r)) printf("\"%s\" = %d\n", exprs[i], r); else printf("\"%s\" -> error\n", exprs[i]); }

    printf("\n=== Application 2: round-robin scheduler (time slice = 3) ===\n");
    int remaining[3] = {5, 2, 7};
    Queue rr; queue_init(&rr, 3);
    for (int i = 0; i < 3; i++) queue_enqueue(&rr, i);
    while (queue_dequeue(&rr, &v)) {
        int run = remaining[v] < 3 ? remaining[v] : 3;
        remaining[v] -= run;
        printf("process %d ran %d unit(s), %d left\n", v, run, remaining[v]);
        if (remaining[v] > 0) queue_enqueue(&rr, v);
    }
    queue_destroy(&rr);
    return 0;
}
