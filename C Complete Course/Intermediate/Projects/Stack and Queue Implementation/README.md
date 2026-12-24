# Stack and Queue Implementation

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Two small libraries: a growable array-based `Stack` and a circular-buffer `Queue`, plus two classic applications (postfix expression evaluation and a round-robin scheduler).

## 2. Requirements

- Stack with push, pop, peek and automatic growth.
- Queue with fixed capacity and wrap-around.
- Postfix evaluator that detects malformed input and division by zero.
- Round-robin CPU scheduling simulation.

## 3. Concepts Demonstrated

- ADT interfaces in headers
- `realloc` growth
- Modular arithmetic for circular buffers
- Applications of LIFO and FIFO

## 4. Files

- `main.c`
- `queue.c`
- `stack.c`
- `queue.h`
- `stack.h`

## 5. Architecture / Design

`Stack` doubles its capacity when full using the safe temporary-pointer `realloc` idiom. `Queue` tracks `head` and `count` instead of `head`/`tail` so full and empty are unambiguous.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c queue.c stack.c -o stack_and_queue_implementation
./stack_and_queue_implementation 
```

## 7. Sample Execution


```text
=== Stack (LIFO) ===
peek = 36, size = 6, capacity = 8
pop order: 36 25 16 9 4 1 
pop on empty stack returns 0 (failure)

=== Queue (FIFO, circular buffer) ===
enqueue 1 -> ok
enqueue 2 -> ok
enqueue 3 -> ok
enqueue 4 -> full
dequeued 1, enqueue 5 -> ok (wraps around)
remaining in order: 2 3 5 

=== Application 1: postfix evaluation ===
"3 4 + 2 *" = 14
"10 2 8 * + 3 -" = 23
"5 0 /" -> error
"1 +" -> error

=== Application 2: round-robin scheduler (time slice = 3) ===
process 0 ran 3 unit(s), 2 left
process 1 ran 2 unit(s), 0 left
process 2 ran 3 unit(s), 4 left
process 0 ran 2 unit(s), 0 left
process 2 ran 3 unit(s), 1 left
process 2 ran 1 unit(s), 0 left
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

All operations return a success flag; the postfix evaluator checks stack underflow, unknown operators, a zero divisor and leftover operands.

## 9. Possible Improvements

- Growable queue.
- Generic element type via `void *` and element size.
- Infix-to-postfix converter (shunting-yard).
- Priority scheduling using a heap.

