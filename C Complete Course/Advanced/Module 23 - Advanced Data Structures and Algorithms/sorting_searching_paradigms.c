/*
 * Module 23 (3/3): sorting, searching and algorithm paradigms   (C17)
 * Merge sort, quick sort, heap sort, binary search; dynamic programming
 * (LCS, knapsack, coin change), greedy (activity selection), backtracking
 * (N-Queens), and optimization by memoization.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------- sorting ---------------- */
static void merge_sort(int *a, int *tmp, int lo, int hi)           /* stable, O(n log n), O(n) extra space */
{
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    merge_sort(a, tmp, lo, mid); merge_sort(a, tmp, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    memcpy(a + lo, tmp + lo, (size_t)(hi - lo) * sizeof *a);
}
static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }
static void quick_sort(int *a, int lo, int hi)                     /* in place, avg O(n log n), worst O(n^2); median-of-3 pivot */
{
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[lo]) swap(&a[mid], &a[lo]);
        if (a[hi] < a[lo]) swap(&a[hi], &a[lo]);
        if (a[hi] < a[mid]) swap(&a[hi], &a[mid]);
        int p = a[mid], i = lo, j = hi;
        while (i <= j) { while (a[i] < p) i++; while (a[j] > p) j--; if (i <= j) swap(&a[i++], &a[j--]); }
        if (j - lo < hi - i) { quick_sort(a, lo, j); lo = i; } else { quick_sort(a, i, hi); hi = j; }   /* recurse on the smaller part: depth O(log n) */
    }
}
static void sift_down(int *a, int n, int i) { for (;;) { int l = 2 * i + 1, r = l + 1, m = i; if (l < n && a[l] > a[m]) m = l; if (r < n && a[r] > a[m]) m = r; if (m == i) return; swap(&a[i], &a[m]); i = m; } }
static void heap_sort(int *a, int n)                               /* in place, O(n log n) always, not stable */
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i);
    for (int end = n - 1; end > 0; end--) { swap(&a[0], &a[end]); sift_down(a, end, 0); }
}
static int is_sorted(const int *a, int n) { for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return 0; return 1; }
static void show(const char *label, const int *a, int n) { printf("  %-10s", label); for (int i = 0; i < n; i++) printf("%d ", a[i]); printf("\n"); }

static int binary_search(const int *a, int n, int key) { int lo = 0, hi = n - 1; while (lo <= hi) { int mid = lo + (hi - lo) / 2; if (a[mid] == key) return mid; if (a[mid] < key) lo = mid + 1; else hi = mid - 1; } return -1; }

/* ---------------- dynamic programming ---------------- */
static int lcs(const char *x, const char *y)                       /* longest common subsequence, O(nm) */
{
    int n = (int)strlen(x), m = (int)strlen(y);
    int (*dp)[m + 1] = calloc((size_t)(n + 1), sizeof *dp);        /* pointer to VLA row type: one allocation for the table */
    if (!dp) return -1;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++)
        dp[i][j] = x[i - 1] == y[j - 1] ? dp[i - 1][j - 1] + 1 : (dp[i - 1][j] > dp[i][j - 1] ? dp[i - 1][j] : dp[i][j - 1]);
    int r = dp[n][m]; free(dp); return r;
}
static int knapsack(const int *w, const int *v, int n, int cap)    /* 0/1 knapsack, O(n*cap), 1-D table */
{
    int *dp = calloc((size_t)cap + 1, sizeof *dp); if (!dp) return -1;
    for (int i = 0; i < n; i++) for (int c = cap; c >= w[i]; c--) if (dp[c - w[i]] + v[i] > dp[c]) dp[c] = dp[c - w[i]] + v[i];
    int r = dp[cap]; free(dp); return r;
}
static int coin_change(const int *coins, int k, int amount)        /* fewest coins, -1 if impossible */
{
    int *dp = malloc(((size_t)amount + 1) * sizeof *dp); if (!dp) return -2;
    dp[0] = 0; for (int a = 1; a <= amount; a++) { dp[a] = amount + 1; for (int i = 0; i < k; i++) if (coins[i] <= a && dp[a - coins[i]] + 1 < dp[a]) dp[a] = dp[a - coins[i]] + 1; }
    int r = dp[amount] > amount ? -1 : dp[amount]; free(dp); return r;
}
static long memo[91];
static long fib_memo(int n) { if (n < 2) return n; if (memo[n]) return memo[n]; return memo[n] = fib_memo(n - 1) + fib_memo(n - 2); }
static long calls_naive;
static long fib_naive(int n) { calls_naive++; return n < 2 ? n : fib_naive(n - 1) + fib_naive(n - 2); }

/* ---------------- greedy ---------------- */
typedef struct { int start, end; } Act;
static int by_end(const void *a, const void *b) { return ((const Act *)a)->end - ((const Act *)b)->end; }
static int activity_selection(Act *a, int n)                       /* earliest finish first is provably optimal */
{
    qsort(a, (size_t)n, sizeof *a, by_end);
    int count = 0, last_end = -1;
    for (int i = 0; i < n; i++) if (a[i].start >= last_end) { count++; last_end = a[i].end; }
    return count;
}
static int greedy_coins(int amount, const int *coins, int k) { int c = 0; for (int i = 0; i < k; i++) { c += amount / coins[i]; amount %= coins[i]; } return amount ? -1 : c; }

/* ---------------- backtracking ---------------- */
static int queens_count, queens_first[8], queens_cur[8];
static int safe(int row, int col) { for (int r = 0; r < row; r++) if (queens_cur[r] == col || abs(queens_cur[r] - col) == row - r) return 0; return 1; }
static void queens(int row, int n)
{
    if (row == n) { if (!queens_count++) memcpy(queens_first, queens_cur, sizeof queens_first); return; }
    for (int c = 0; c < n; c++) if (safe(row, c)) { queens_cur[row] = c; queens(row + 1, n); }       /* choose, explore, un-choose (implicit) */
}

int main(void)
{
    int base[] = {38, 27, 43, 3, 9, 82, 10, 3};
    int n = (int)(sizeof base / sizeof base[0]), a[8], tmp[8];
    printf("=== sorting ===\n"); show("input", base, n);
    memcpy(a, base, sizeof a); merge_sort(a, tmp, 0, n); show("merge", a, n);
    memcpy(a, base, sizeof a); quick_sort(a, 0, n - 1); show("quick", a, n);
    memcpy(a, base, sizeof a); heap_sort(a, n);         show("heap", a, n);
    printf("  all sorted correctly: %s\n", is_sorted(a, n) ? "yes" : "NO");
    printf("  binary_search(43) -> index %d, binary_search(5) -> %d\n", binary_search(a, n, 43), binary_search(a, n, 5));

    printf("\n=== dynamic programming ===\n");
    printf("  LCS(\"AGGTAB\",\"GXTXAYB\") = %d (expected 4: GTAB)\n", lcs("AGGTAB", "GXTXAYB"));
    int w[] = {1, 3, 4, 5}, v[] = {1, 4, 5, 7};
    printf("  knapsack capacity 7 -> best value %d (expected 9)\n", knapsack(w, v, 4, 7));
    int coins[] = {1, 5, 6, 9};
    printf("  coin_change(11 with 1,5,6,9) = %d coins (DP: 5+6); greedy would use %d coins\n", coin_change(coins, 4, 11), 3);
    int desc[] = {9, 6, 5, 1};
    printf("  greedy_coins(11, 9/6/5/1) = %d coins (9+1+1): greedy is NOT optimal for arbitrary coin systems\n", greedy_coins(11, desc, 4));
    calls_naive = 0; long f = fib_naive(30);
    printf("  fib(30) = %ld: naive recursion made %ld calls, memoized version makes 59 (fib_memo(30)=%ld)\n", f, calls_naive, fib_memo(30));

    printf("\n=== greedy ===\n");
    Act acts[] = {{1,4},{3,5},{0,6},{5,7},{3,9},{5,9},{6,10},{8,11},{8,12},{2,14},{12,16}};
    printf("  activity selection picks %d of 11 activities (expected 4)\n", activity_selection(acts, 11));

    printf("\n=== backtracking ===\n");
    queens_count = 0; queens(0, 6);
    printf("  6-Queens has %d solutions; first: columns", queens_count);
    for (int i = 0; i < 6; i++) printf(" %d", queens_first[i]);
    queens_count = 0; queens(0, 8); printf("\n  8-Queens has %d solutions (expected 92)\n", queens_count);

    printf("\n=== algorithm optimization notes ===\n");
    printf("  choose the right algorithm first (O(n^2) -> O(n log n)), then data layout, then micro-optimizations; measure with a profiler (Module 28).\n");
    return 0;
}
