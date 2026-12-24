# Module 23: Advanced Data Structures and Algorithms

> **Level:** Advanced | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Module 20 gave you the basic structures. Here you implement the structures and algorithms behind databases, file systems, compilers and routing: self-balancing trees, tries, probing hash tables, shortest-path and spanning-tree algorithms, divide-and-conquer sorts, dynamic programming, greedy methods and backtracking. The folder contains three programs: `advanced_data_structures_and_algorithms.c` (structures), `graph_algorithms.c` and `sorting_searching_paradigms.c`.

## 2. Learning Objectives

By the end of this module you will be able to:

- Implement and explain AVL and left-leaning red-black trees, B-trees and tries.
- Resolve hash collisions with chaining and open addressing.
- Apply Dijkstra, Bellman-Ford, Floyd-Warshall, Kruskal, Prim and topological sorting, and choose between them.
- Implement merge, quick and heap sort and binary search and compare their complexity.
- Recognize when to use dynamic programming, greedy algorithms or backtracking.
- Optimize algorithms by changing complexity first.

## 3. Prerequisites

Modules 12-14, 20 (pointers, memory, structures, basic data structures and Big O) and recursion.

## 4. Detailed Conceptual Explanation

### 4.1. Advanced linked lists

Techniques beyond push/pop: **Floyd's tortoise-and-hare** finds cycles and the middle node in O(n) time and O(1) space; **merging sorted lists** with a dummy head node; in-place reversal; sentinel nodes; XOR and skip lists (probabilistic O(log n) search). The program detects a cycle, finds the middle and merges two sorted lists.

### 4.2. Advanced tree structures

Plain BSTs degrade to O(n) when keys arrive sorted (the demo shows height 15 for 15 keys). **Self-balancing** trees keep height O(log n) with rotations on insert/delete, and are the backbone of ordered maps and database indexes.

### 4.3. AVL trees

Each node stores its height; the **balance factor** (left height - right height) must stay in [-1, 1]. After an insert, fix imbalance with one of four cases: left-left (right rotation), right-right (left rotation), left-right and right-left (double rotations). Strictly balanced: fastest lookups, more rotations on updates. Height <= about 1.44 log2(n).

### 4.4. Red-black trees

Nodes are red or black with rules: root black, no two consecutive reds, every root-to-leaf path has the same number of black nodes. These give height <= 2 log2(n+1) with fewer rotations than AVL: used in `std::map`, the Linux kernel (CFS scheduler) and Java's TreeMap. The demo uses the compact **left-leaning** variant (Sedgewick): rotate left if the right child is red, rotate right on two reds in a row, flip colors if both children are red. Full deletion is longer; production code usually uses the classic algorithm from CLRS.

### 4.5. B-trees

A **B-tree** of minimum degree t stores up to 2t-1 sorted keys per node and up to 2t children; all leaves are at the same depth. Nodes are sized to a disk page or cache line, so one node access reads many keys: that is why databases and file systems (ext4, NTFS, SQLite, PostgreSQL) use B-trees/B+trees. Insertion splits full nodes on the way down. Search O(log n) with a large base.

### 4.6. Tries

A **trie** (prefix tree) stores strings character by character; each root-to-node path spells a prefix. Lookup and insert are O(length of the key) independent of the number of keys; supports prefix queries (autocomplete, IP routing, spell-check). Cost: memory (26 pointers per node here; use hash maps or compressed/radix tries to cut it).

### 4.7. Advanced hashing and Collision resolution

Good hash functions are fast and spread keys uniformly (djb2, FNV-1a, MurmurHash, SipHash for hash-flooding resistance). **Chaining** keeps a list per bucket; **open addressing** stores everything in the array and probes on collision: linear probing (`i+1`, cache-friendly but clustering, shown in the demo: 4 keys in one cluster need 1,2,3,4 probes), quadratic probing, double hashing. Deletion in open addressing needs tombstones. Resize and rehash at load factor ~0.7. Worst case is O(n) when all keys collide.

### 4.8. Graph algorithms

Choose by problem: unweighted shortest path = BFS (Module 20); non-negative weights single-source = **Dijkstra**; negative edges = **Bellman-Ford**; all pairs = **Floyd-Warshall**; cheapest connecting tree = **Kruskal**/**Prim**; dependency ordering = **topological sort**.

### 4.9. Dijkstra's algorithm

Greedily settles the unvisited vertex with the smallest tentative distance and relaxes its edges. Requires non-negative weights. O(V^2) with an array, O((V+E) log V) with a binary heap. The demo prints distances and reconstructed paths using a `prev` array.

### 4.10. Bellman-Ford algorithm

Relaxes all edges V-1 times; a further pass that still improves a distance proves a **negative cycle**. O(VE). Handles negative edge weights, unlike Dijkstra. Used in distance-vector routing (RIP).

### 4.11. Floyd-Warshall algorithm

Dynamic programming over intermediate vertices: `d[i][j] = min(d[i][j], d[i][k] + d[k][j])` for k = 0..V-1. All-pairs shortest paths in O(V^3) time and O(V^2) space; handles negative edges (not negative cycles).

### 4.12. Minimum spanning trees, Kruskal's algorithm and Prim's algorithm

An **MST** connects all vertices with minimum total weight and no cycles. **Kruskal** sorts edges and adds each one that joins two different components, tracked with **union-find** (path compression + union by rank, nearly O(1) amortized): O(E log E). **Prim** grows one tree from a start vertex, always adding the cheapest edge leaving the tree: O(V^2) or O(E log V) with a heap. Both give the same weight (33 in the demo).

### 4.13. Topological sorting

A linear order of a **DAG** such that every edge u->v has u before v (build order, course prerequisites). **Kahn's algorithm** repeatedly removes vertices with in-degree 0; leftover vertices mean a cycle. DFS finishing-order is the alternative. O(V+E).

### 4.14. Advanced sorting algorithms, Merge sort, Quick sort and Heap sort

**Merge sort**: divide, sort halves, merge; stable, O(n log n) always, O(n) extra space. **Quick sort**: partition around a pivot; average O(n log n), worst O(n^2); in place; median-of-three and recursing on the smaller side keeps depth O(log n). **Heap sort**: build a max-heap, repeatedly extract the max; O(n log n) always, in place, not stable. The C library `qsort` is typically an introsort/merge hybrid. Any comparison sort needs at least O(n log n) comparisons; counting/radix sort beat that for bounded integer keys.

### 4.15. Searching algorithms

**Linear search** O(n); **binary search** O(log n) on sorted random-access data (watch the midpoint overflow: `lo + (hi-lo)/2`); **hash lookup** O(1) average; **tree search** O(log n) when balanced; **trie** O(key length). Interpolation search averages O(log log n) on uniform data.

### 4.16. Dynamic programming

Solve overlapping subproblems once and store the results (memoization = top-down, tabulation = bottom-up). Requires **optimal substructure**. Demos: Longest Common Subsequence O(nm), 0/1 knapsack O(n*capacity), minimum coin change, and memoized Fibonacci (2,692,537 calls naive vs 59 memoized for n = 30).

### 4.17. Greedy algorithms

Make the locally best choice at each step; correct only when a *greedy-choice property* can be proven (activity selection by earliest finish time, Huffman coding, Kruskal/Prim, Dijkstra). The demo shows greedy **failing** for coins {9,6,5,1} (greedy 3 coins vs optimal 2 for amount 11).

### 4.18. Backtracking

Build a solution incrementally, abandon (**prune**) a branch as soon as it violates a constraint, and undo the last choice. Used for N-Queens (92 solutions for N=8), Sudoku, permutations, subset sum, maze search. Worst case exponential; good pruning makes it practical.

### 4.19. Algorithm optimization

Order of impact: **(1)** a better algorithm/complexity (O(n^2) -> O(n log n)), **(2)** better data structure, **(3)** avoid repeated work (memoize, hoist invariants), **(4)** cache-friendly layout (arrays over linked lists, row-major traversal), **(5)** compiler optimization (`-O2`), **(6)** micro-tuning. Always measure first with a profiler (Module 28) and keep a correctness test.

## 5. Syntax and Rules

```c
/* AVL rebalance */   bal = h(l) - h(r);  if (bal > 1 && k < n->l->key) return rot_right(n);
/* union-find */      int find(int x){ return p[x]==x ? x : (p[x]=find(p[x])); }
/* relax edge */      if (d[u] + w < d[v]) d[v] = d[u] + w;
/* DP table */        dp[i][j] = s[i-1]==t[j-1] ? dp[i-1][j-1]+1 : max(dp[i-1][j], dp[i][j-1]);
```

## 6. Practical Examples

```c
/* binary search without midpoint overflow */
int lo = 0, hi = n - 1;
while (lo <= hi) { int mid = lo + (hi - lo) / 2; /* ... */ }
```

## 7. Source Code Explanation

The file [`advanced_data_structures_and_algorithms.c`](advanced_data_structures_and_algorithms.c) is the runnable companion to this README. Additional runnable programs in this folder: `graph_algorithms.c`, `sorting_searching_paradigms.c`.

**Program 1** (`advanced_data_structures_and_algorithms.c`): AVL vs plain BST on sorted input (heights 4 vs 15), LLRB tree with a black-height validity check, a B-tree printed level by level, a trie with prefix collection, a linear-probing hash table showing probe counts for a collision cluster, and Floyd/merge/middle list techniques. **Program 2** (`graph_algorithms.c`): all six graph algorithms on small hand-checked graphs. **Program 3** (`sorting_searching_paradigms.c`): three sorts verified against each other, binary search, four DP problems, greedy selection, N-Queens, and memoization. All three are clean under AddressSanitizer/UBSan; expected values are checked inside the output (e.g. 92 solutions for 8-Queens).

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic advanced_data_structures_and_algorithms.c -o advanced_data_structures_and_algorithms
./advanced_data_structures_and_algorithms
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g advanced_data_structures_and_algorithms.c -o advanced_data_structures_and_algorithms
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined advanced_data_structures_and_algorithms.c -o advanced_data_structures_and_algorithms_san
./advanced_data_structures_and_algorithms_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `advanced_data_structures_and_algorithms.exe`; run it as `./advanced_data_structures_and_algorithms.exe` (or `advanced_data_structures_and_algorithms.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== AVL tree vs plain BST on sorted input 1..15 ===
AVL height = 4 (balanced, log2(15) ~ 4), plain BST height = 15 (degenerate list)
AVL inorder: 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 

=== left-leaning red-black tree, keys 1..31 inserted in order ===
height = 5, black-height valid = yes, root is black, no right-leaning reds by construction
(red-black guarantees height <= 2*log2(n+1) = 10 for n = 31)

=== B-tree (min degree 2), keys 1..10 ===
[4]
    [2]
        [1]
        [3]
    [6 8]
        [5]
        [7]
        [9 10]

=== trie ===
words with prefix 'car': car card care 
prefix 'cow' present? no, word 'do' stored? yes

=== open addressing (linear probing), table size 11 ===
insert  5 needed 1 probe(s)
insert 16 needed 2 probe(s)
insert 27 needed 3 probe(s)
insert 38 needed 4 probe(s)
insert  7 needed 3 probe(s)
find 38 -> found (value 380); find 49 -> missing
collision resolution: chaining (Module 20) vs open addressing (probing: linear/quadratic/double hashing); keep load factor < ~0.7

=== linked list techniques ===
middle of 1,3,5,7,9 = 5
merged sorted lists: 1 2 3 4 5 6 7 8 9 10 
has_cycle before = 0; after linking the tail back = 1


======== graph_algorithms.c (separate program: gcc ... graph_algorithms.c -o graph_algorithms) ========
=== Dijkstra from vertex 0 ===
  0 -> 0: dist  0  path: 0
  0 -> 1: dist  7  path: 0 1
  0 -> 2: dist  9  path: 0 2
  0 -> 3: dist 20  path: 0 2 3
  0 -> 4: dist 20  path: 0 2 5 4
  0 -> 5: dist 11  path: 0 2 5

=== Bellman-Ford ===
  distances from 0: 0 4 1 5, negative cycle: no
  graph with cycle weight -1: negative cycle detected = yes

=== Floyd-Warshall all-pairs ===
    0   3   5   6 
    5   0   2   3 
    3   6   0   1 
    2   5   7   0 

=== Kruskal MST (union-find) ===
  take 2-5 (w=2)
  take 3-4 (w=6)
  take 0-1 (w=7)
  take 0-2 (w=9)
  take 4-5 (w=9)
  MST weight = 33

=== Prim MST ===
  MST weight = 33 (same as Kruskal), edges: 0-1 0-2 4-3 5-4 2-5

=== Topological sort (Kahn) ===
  valid order: shirt -> trousers -> tie -> belt -> shoes -> jacket


======== sorting_searching_paradigms.c (separate program: gcc ... sorting_searching_paradigms.c -o sorting_searching_paradigms) ========
=== sorting ===
  input     38 27 43 3 9 82 10 3 
  merge     3 3 9 10 27 38 43 82 
  quick     3 3 9 10 27 38 43 82 
  heap      3 3 9 10 27 38 43 82 
  all sorted correctly: yes
  binary_search(43) -> index 6, binary_search(5) -> -1

=== dynamic programming ===
  LCS("AGGTAB","GXTXAYB") = 4 (expected 4: GTAB)
  knapsack capacity 7 -> best value 9 (expected 9)
  coin_change(11 with 1,5,6,9) = 2 coins (DP: 5+6); greedy would use 3 coins
  greedy_coins(11, 9/6/5/1) = 3 coins (9+1+1): greedy is NOT optimal for arbitrary coin systems
  fib(30) = 832040: naive recursion made 2692537 calls, memoized version makes 59 (fib_memo(30)=832040)

=== greedy ===
  activity selection picks 4 of 11 activities (expected 4)

... (output truncated: 6 more lines)
```

## 10. Common Mistakes

**1. Forgetting to update heights after rotation**  
AVL balance factors become wrong; update the lower node first.

**2. Using Dijkstra with negative edges**  
Wrong answers: use Bellman-Ford.

**3. Treating `INF + weight` as valid**  
Overflow: guard with `dist[u] < INF`.

**4. Greedy without proof**  
Looks right on examples, fails on others (coin example).

**5. Quick sort with a bad pivot**  
O(n^2) on sorted input: use median-of-three/random pivot and recurse on the smaller part.

**6. Recursion depth in backtracking/DFS**  
Stack overflow for large inputs: convert to an explicit stack.

## 11. Best Practices

- Test each structure with an invariant checker (balance, black-height, sortedness).
- Use `lo + (hi-lo)/2`.
- Use sentinels (`INF`) carefully to avoid overflow.
- Validate algorithms against a brute-force version on small inputs.
- Measure before optimizing.
- Free every node recursively and run ASan.

## 12. Practice Exercises

### Beginner (5)

1. Insert 1..7 into an AVL tree and print the inorder traversal and height.
   *Hint: Compare with plain BST.*
2. Search a word in the trie.
   *Hint: Walk characters.*
3. Binary search for a missing key.
   *Hint: Return -1.*
4. Insert colliding keys in the probing table and count probes.
   *Hint: Keys 5, 16, 27.*
5. Run Dijkstra and print the path to vertex 4.
   *Hint: `prev` array.*

### Intermediate (3)

6. Add AVL delete.
   *Hint: Rebalance on the way back up.*
7. Implement Dijkstra with the binary min-heap from Module 20.
   *Hint: O((V+E) log V).*
8. Count inversions with a merge-sort variant.
   *Hint: Add during merge.*

### Challenging (2)

9. Implement B-tree search and deletion for t = 3.
   *Hint: CLRS chapter 18.*
10. Solve Sudoku with backtracking and constraint-based pruning; measure the node count with/without pruning.
   *Hint: Candidate sets in bitmasks.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. Why balance a BST?
2. AVL vs red-black?
3. Why do databases use B-trees?
4. Trie lookup complexity?
5. Chaining vs open addressing?
6. Dijkstra's limitation?
7. Bellman-Ford complexity and use?
8. Kruskal vs Prim?
9. Merge vs quick vs heap sort?
10. When does DP apply?
11. Is greedy always optimal?
12. How does backtracking prune?

### Answers

1. Sorted input degrades it to O(n); balancing keeps O(log n).
2. AVL is stricter (faster lookups), red-black fewer rotations (faster updates).
3. Few levels and page-sized nodes minimize disk reads.
4. O(key length).
5. Lists per bucket vs probing within the array.
6. Non-negative edge weights only.
7. O(VE); negative edges and negative-cycle detection.
8. Edge sorting with union-find vs growing one tree from a vertex.
9. Stable O(n log n) with extra space; fast average in place with O(n^2) worst; O(n log n) in place, not stable.
10. Overlapping subproblems and optimal substructure.
11. No, only with the greedy-choice property.
12. Abandons partial solutions that violate constraints.

## 14. Quick Revision

- Rotations keep BST order and restore balance.
- B-tree = wide nodes for disks; trie = prefix tree.
- Dijkstra (no negatives), Bellman-Ford (negatives), Floyd (all pairs).
- MST: Kruskal (union-find), Prim (grow).
- Sorts: merge stable, quick fast average, heap guaranteed in place.
- DP = memoize overlapping subproblems; greedy needs proof; backtracking prunes.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
