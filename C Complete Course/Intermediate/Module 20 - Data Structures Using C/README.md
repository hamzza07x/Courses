# Module 20: Data Structures Using C

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Data structures organize data so that the operations you need are efficient. This module implements the classic structures from scratch in C, in one compact file, and explains when to use each and what each operation costs (Big O).

## 2. Learning Objectives

By the end of this module you will be able to:

- Define an abstract data type and explain interface vs implementation.
- Analyze time and space complexity using Big O notation.
- Implement singly, doubly and circular linked lists.
- Implement stacks (array and linked), queues, circular queues, priority queues and deques.
- Implement binary search trees with traversals, a binary heap, a hash table and graphs with BFS/DFS.

## 3. Prerequisites

Modules 08-14 (functions, arrays, pointers, dynamic memory, structures). Recursion from Module 08/11.

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to data structures and Abstract data types

A **data structure** is a way to store and organize data; an **abstract data type (ADT)** specifies behavior (operations and their meaning) without fixing the representation: a *stack* is 'push, pop, peek, LIFO' whether it is built on an array or a linked list. In C you express an ADT with a header of prototypes and an opaque `struct`.

### 4.2. Time and space complexity and Big O notation

**Time complexity** counts basic steps as a function of input size n; **space complexity** counts extra memory. **Big O** gives an upper bound that ignores constants: O(1) constant, O(log n) logarithmic (halving), O(n) linear, O(n log n) (good sorts), O(n^2) quadratic (nested loops), O(2^n) exponential. Always state best/average/worst: a BST insert is O(log n) average but O(n) worst case (sorted input).

### 4.3. Linear data structures and Arrays

Elements form a sequence. **Arrays**: contiguous, O(1) index access, O(n) insert/delete in the middle, fixed size (or grown by `realloc`), excellent cache behavior.

### 4.4. Linked lists and Singly linked lists

Nodes linked by pointers. **Singly linked list**: each node has `next`. Insert/delete at the front O(1); search O(n); no random access; extra pointer per node; no shifting on insert. The demo reverses a list in place and deletes a node using a pointer-to-pointer, which removes the special case for the head.

### 4.5. Doubly linked lists

Each node has `prev` and `next`: traverse both ways and delete a known node in O(1). Costs more memory and more pointer updates (bugs!). Keep `head` and `tail` plus a size.

### 4.6. Circular linked lists

The last node points back to the first. Keeping a pointer to the **tail** gives O(1) access to both ends (`tail->next` is the head). Used for round-robin scheduling, buffers, and Josephus problems. Traverse with a count or until you return to the start, not until NULL.

### 4.7. Stacks, Stack implementation using arrays and Stack implementation using linked lists

LIFO: `push`, `pop`, `peek`. **Array stack**: fixed capacity, O(1), cache friendly, check overflow/underflow. **Linked stack**: push/pop at the head, unlimited by capacity (limited by memory), one allocation per push. Applications: function calls, undo, expression evaluation, balanced-bracket checking (`balanced()`), DFS.

### 4.8. Queues

FIFO: `enqueue` at the rear, `dequeue` from the front. A naive array queue wastes space as the head advances; use a circular array or a linked list with head and tail pointers. Applications: scheduling, buffering, BFS.

### 4.9. Circular queues

An array with `head` and `count` where indexes wrap with `% capacity`, so freed slots are reused. Distinguish full from empty using a count (or leave one slot unused). The demo wraps around after two dequeues.

### 4.10. Priority queues and Heaps

A **priority queue** dequeues the element with the highest (or lowest) priority. The usual implementation is a **binary heap**: a complete binary tree stored in an array with parent(i) = (i-1)/2 and children 2i+1, 2i+2, keeping every parent <= its children (min-heap). Insert = append and *sift up*, extract-min = replace root with last and *sift down*: both O(log n); peek O(1). Heaps power heapsort, Dijkstra, schedulers.

### 4.11. Deques

A **double-ended queue** supports push/pop at both ends in O(1). Implemented here as a circular array; a doubly linked list also works.

### 4.12. Trees, Binary trees and Binary search trees

A **tree** is a hierarchy of nodes (root, children, leaves, height). A **binary tree** has at most two children. A **binary search tree (BST)** keeps left keys < node < right keys so search/insert/delete follow one path: O(h), where h is height: O(log n) if balanced, O(n) if degenerate (see AVL/red-black trees in Module 23).

### 4.13. Tree traversal

**Inorder** (left, node, right) visits a BST in sorted order; **preorder** (node, left, right) is used to copy/serialize; **postorder** (left, right, node) is used to free/evaluate. **Level-order** uses a queue. Recursive versions are short, but depth equals tree height.

### 4.14. Hash tables

Map keys to array indexes with a **hash function**; **collisions** (two keys, one bucket) are resolved here by **separate chaining** (a list per bucket). Average O(1) insert/lookup/delete if the load factor stays low; O(n) worst case. Resize and rehash when the table fills. Good hash functions spread keys evenly (djb2 in the demo).

### 4.15. Graph fundamentals and Graph representation

A **graph** has vertices and edges (directed or undirected, weighted or not). **Adjacency matrix**: V x V array, O(1) edge test, O(V^2) space: good for dense graphs. **Adjacency list**: array of lists, O(V+E) space: good for sparse graphs (used in the demo).

### 4.16. Graph traversal: BFS and DFS

**BFS** (breadth-first) explores by layers using a queue and finds shortest paths in unweighted graphs. **DFS** (depth-first) goes as deep as possible first using recursion/a stack; used for connectivity, cycle detection and topological sorting. Both are O(V+E) with an adjacency list; use a `visited` array to avoid infinite loops.

## 5. Syntax and Rules

```c
typedef struct Node { int val; struct Node *next; } Node;
Node *push_front(Node *head, int v);       /* returns the new head */
void  s_remove(Node **head, int v);        /* pointer-to-pointer: no head special case */
typedef struct { int data[CAP]; int top; } ArrayStack;
parent = (i - 1) / 2;   left = 2*i + 1;   right = 2*i + 2;
```

## 6. Practical Examples

```c
/* delete value v from a singly linked list without a special case for the head */
Node **pp = &head;
while (*pp && (*pp)->val != v) pp = &(*pp)->next;
if (*pp) { Node *dead = *pp; *pp = dead->next; free(dead); }
```

## 7. Source Code Explanation

The file [`data_structures_using_c.c`](data_structures_using_c.c) is the runnable companion to this README.

Each structure has its own section with a short comment on its complexity. All dynamic memory is freed (`s_free`, `d_free`, `c_free`, `bst_free`, `ht_free`, `graph_free`) and the program is clean under AddressSanitizer/UBSan. Capacities are small on purpose so overflow behavior (`FULL`) and wrap-around are visible in the output. The final output shows BFS and DFS orders on a 6-vertex graph.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic data_structures_using_c.c -o data_structures_using_c
./data_structures_using_c
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g data_structures_using_c.c -o data_structures_using_c
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined data_structures_using_c.c -o data_structures_using_c_san
./data_structures_using_c_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `data_structures_using_c.exe`; run it as `./data_structures_using_c.exe` (or `data_structures_using_c.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== ADT idea ===
An abstract data type defines operations (push, pop, enqueue...) and their behavior, not the layout; the structs below are implementations.

=== complexity (Big O) cheat-sheet ===
array access O(1) | search unsorted O(n) | binary search O(log n) | list insert-front O(1), search O(n)
stack/queue push-pop O(1) | heap insert/extract O(log n) | BST O(log n) avg, O(n) worst | hash avg O(1), worst O(n)
space: each structure above is O(n) for n elements

=== singly linked list ===
50 -> 40 -> 30 -> 20 -> 10 -> NULL
reversed: 10 -> 20 -> 30 -> 40 -> 50 -> NULL
remove 30: 10 -> 20 -> 40 -> 50 -> NULL

=== doubly linked list ===
forward: 1 2 3 4 | backward: 4 3 2 1 

=== circular linked list ===
walk 10 steps over 4 nodes: 1 2 3 4 1 2 3 4 1 2 (wraps around)

=== stack (array and linked) ===
array stack pops: 3 2 1 | linked stack pops: 300 200 100 
balanced("{[()]}")=1 balanced("([)]")=0

=== circular queue ===
enqueue 1: ok  enqueue 2: ok  enqueue 3: ok  enqueue 4: ok  enqueue 5: FULL  
after 2 dequeues + enqueue 99 (wrap-around): 3 4 99 

=== deque ===
popped front=0 back=3, remaining count=2

=== priority queue (min-heap) ===
extract order (ascending): 3 7 11 19 25 42 
(a heap is a complete binary tree in an array: parent(i)=(i-1)/2, children 2i+1 and 2i+2)

=== binary search tree ===
inorder  : 20 30 40 50 60 70 80 (sorted!)
preorder : 50 30 20 40 70 60 80 
postorder: 20 40 30 60 80 70 50 
height=3 contains(60)=1 contains(65)=0

=== hash table ===
bob=999, carol=33, zed missing; longest chain with 7 buckets = 2 (collisions handled by chaining)

=== graph: adjacency list, BFS, DFS ===
BFS from 0: 0 2 1 4 3 5 
DFS from 0: 0 2 4 5 3 1 
matrix vs list: matrix O(V^2) space, O(1) edge test; list O(V+E) space, better for sparse graphs
```

## 10. Common Mistakes

**1. Losing the list head**  
Overwriting `head` before linking leaks the list.

**2. Forgetting to free nodes or free in the wrong order**  
Free the next pointer *before* freeing the node.

**3. Dereferencing NULL at the end of a list**  
Test `node != NULL` before `->`.

**4. Mixing up full/empty in circular queues**  
Use a count.

**5. Unbalanced BST degenerates to O(n)**  
Inserting sorted keys makes a linked list.

## 11. Best Practices

- Write create/destroy functions per type and keep ownership clear.
- Draw pointer diagrams before coding list operations.
- Handle empty, one-element and many-element cases.
- Check every `malloc`.
- Test with ASan/Valgrind.
- Pick the structure from the operations you need, not by habit.

## 12. Practice Exercises

### Beginner (5)

1. Insert at the end of a singly linked list and print it.
   *Hint: Walk to the tail.*
2. Count the nodes of a list.
   *Hint: Loop.*
3. Push/pop on an array stack with overflow checks.
   *Hint: top index.*
4. Enqueue/dequeue on a circular queue.
   *Hint: `%` wrap.*
5. Search for a key in a BST.
   *Hint: Loop left/right.*

### Intermediate (3)

6. Delete a node from a doubly linked list given a pointer to it.
   *Hint: Fix prev and next.*
7. Convert infix `(1+2)*3` to postfix with a stack and evaluate.
   *Hint: Operator precedence.*
8. Implement BST delete (leaf, one child, two children).
   *Hint: Inorder successor.*

### Challenging (2)

9. Add resizing to the hash table (rehash at load factor 0.75) and measure chain lengths.
   *Hint: Reinsert all entries.*
10. Implement Dijkstra's algorithm using the min-heap and adjacency lists.
   *Hint: Weighted edges (Module 23 preview).*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is an ADT?
2. Array vs linked list?
3. LIFO vs FIFO?
4. Why use a circular queue?
5. Inorder traversal of a BST yields?
6. Worst-case BST lookup?
7. How does a heap store a tree?
8. What is a hash collision?
9. BFS vs DFS data structures?
10. Matrix vs adjacency list?

### Answers

1. A type defined by its operations and behavior, not its representation.
2. O(1) indexing and cache friendliness vs O(1) insert/delete at known positions and no shifting.
3. Stack vs queue.
4. Reuse of freed slots without shifting.
5. Keys in sorted order.
6. O(n) for a degenerate tree.
7. In an array: parent (i-1)/2, children 2i+1, 2i+2.
8. Two keys mapping to the same bucket.
9. Queue vs stack/recursion.
10. O(V^2) space with O(1) edge test vs O(V+E) space.

## 14. Quick Revision

- ADT = behavior; structure = implementation.
- Big O: constants ignored, worst/average matter.
- Lists: pointer discipline; use pointer-to-pointer for deletion.
- Stack LIFO, queue FIFO, heap = priority queue, O(log n).
- BST O(h); inorder = sorted.
- Hash: O(1) average; graphs: BFS queue, DFS stack.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
