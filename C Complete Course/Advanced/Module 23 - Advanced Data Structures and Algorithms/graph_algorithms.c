/*
 * Module 23 (2/3): graph algorithms                        (C17)
 * Dijkstra, Bellman-Ford, Floyd-Warshall, Kruskal (union-find), Prim,
 * topological sort (Kahn).  Graphs are tiny adjacency matrices/edge lists.
 */
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#define N 6
#define INF 1000000

typedef struct { int u, v, w; } Edge;
static const Edge edges[] = {{0,1,7},{0,2,9},{0,5,14},{1,2,10},{1,3,15},{2,3,11},{2,5,2},{3,4,6},{4,5,9}};   /* undirected, classic example */
#define M ((int)(sizeof edges / sizeof edges[0]))

static void dijkstra(int src)                                      /* non-negative weights; O(V^2) with an array */
{
    int g[N][N], dist[N], prev[N]; bool done[N] = {false};
    for (int i = 0; i < N; i++) { dist[i] = INF; prev[i] = -1; for (int j = 0; j < N; j++) g[i][j] = 0; }
    for (int e = 0; e < M; e++) { g[edges[e].u][edges[e].v] = edges[e].w; g[edges[e].v][edges[e].u] = edges[e].w; }
    dist[src] = 0;
    for (int it = 0; it < N; it++) {
        int u = -1;
        for (int i = 0; i < N; i++) if (!done[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (dist[u] >= INF) break;
        done[u] = true;
        for (int v = 0; v < N; v++) if (g[u][v] && dist[u] + g[u][v] < dist[v]) { dist[v] = dist[u] + g[u][v]; prev[v] = u; }
    }
    for (int i = 0; i < N; i++) {
        printf("  0 -> %d: dist %2d  path:", i, dist[i]);
        int path[N], len = 0; for (int x = i; x >= 0; x = prev[x]) path[len++] = x;
        for (int k = len - 1; k >= 0; k--) printf(" %d", path[k]);
        printf("\n");
    }
}

static void bellman_ford(void)                                     /* handles negative edges; detects negative cycles; O(VE) */
{
    const Edge d[] = {{0,1,4},{0,2,5},{1,2,-3},{2,3,4},{1,3,6}};   /* directed, one negative edge */
    int dist[4] = {0, INF, INF, INF}, m = 5;
    for (int i = 0; i < 3; i++) for (int e = 0; e < m; e++) if (dist[d[e].u] < INF && dist[d[e].u] + d[e].w < dist[d[e].v]) dist[d[e].v] = dist[d[e].u] + d[e].w;
    bool neg_cycle = false;
    for (int e = 0; e < m; e++) if (dist[d[e].u] < INF && dist[d[e].u] + d[e].w < dist[d[e].v]) neg_cycle = true;
    printf("  distances from 0: %d %d %d %d, negative cycle: %s\n", dist[0], dist[1], dist[2], dist[3], neg_cycle ? "yes" : "no");
    const Edge bad[] = {{0,1,1},{1,2,-3},{2,0,1}};                 /* cycle 0->1->2->0 has weight -1 */
    int bd[3] = {0, INF, INF}; bool bc = false;
    for (int i = 0; i < 2; i++) for (int e = 0; e < 3; e++) if (bd[bad[e].u] < INF && bd[bad[e].u] + bad[e].w < bd[bad[e].v]) bd[bad[e].v] = bd[bad[e].u] + bad[e].w;
    for (int e = 0; e < 3; e++) if (bd[bad[e].u] < INF && bd[bad[e].u] + bad[e].w < bd[bad[e].v]) bc = true;
    printf("  graph with cycle weight -1: negative cycle detected = %s\n", bc ? "yes" : "no");
}

static void floyd_warshall(void)                                   /* all pairs, O(V^3) */
{
    int d[4][4] = {{0,3,INF,7},{8,0,2,INF},{5,INF,0,1},{2,INF,INF,0}};
    for (int k = 0; k < 4; k++) for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
        if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
    for (int i = 0; i < 4; i++) { printf("  "); for (int j = 0; j < 4; j++) printf("%3d ", d[i][j]); printf("\n"); }
}

static int parent[N], rnk[N];
static int find(int x) { return parent[x] == x ? x : (parent[x] = find(parent[x])); }          /* path compression */
static bool unite(int a, int b) { a = find(a); b = find(b); if (a == b) return false; if (rnk[a] < rnk[b]) { int t = a; a = b; b = t; } parent[b] = a; if (rnk[a] == rnk[b]) rnk[a]++; return true; }
static int by_weight(const void *a, const void *b) { return ((const Edge *)a)->w - ((const Edge *)b)->w; }

static void kruskal(void)                                          /* sort edges, add if no cycle; O(E log E) */
{
    Edge sorted[M]; for (int i = 0; i < M; i++) sorted[i] = edges[i];
    qsort(sorted, M, sizeof sorted[0], by_weight);
    for (int i = 0; i < N; i++) { parent[i] = i; rnk[i] = 0; }
    int total = 0, used = 0;
    for (int i = 0; i < M && used < N - 1; i++) if (unite(sorted[i].u, sorted[i].v)) { printf("  take %d-%d (w=%d)\n", sorted[i].u, sorted[i].v, sorted[i].w); total += sorted[i].w; used++; }
    printf("  MST weight = %d\n", total);
}

static void prim(void)                                             /* grow one tree from vertex 0; O(V^2) */
{
    int g[N][N] = {{0}}, key[N], par[N]; bool in[N] = {false};
    for (int e = 0; e < M; e++) { g[edges[e].u][edges[e].v] = edges[e].w; g[edges[e].v][edges[e].u] = edges[e].w; }
    for (int i = 0; i < N; i++) { key[i] = INF; par[i] = -1; }
    key[0] = 0; int total = 0;
    for (int it = 0; it < N; it++) {
        int u = -1; for (int i = 0; i < N; i++) if (!in[i] && (u < 0 || key[i] < key[u])) u = i;
        in[u] = true; total += key[u];
        for (int v = 0; v < N; v++) if (g[u][v] && !in[v] && g[u][v] < key[v]) { key[v] = g[u][v]; par[v] = u; }
    }
    printf("  MST weight = %d (same as Kruskal), edges:", total);
    for (int i = 1; i < N; i++) printf(" %d-%d", par[i], i);
    printf("\n");
}

static void topological_sort(void)                                 /* Kahn: repeatedly remove vertices with indegree 0; O(V+E) */
{
    const char *name[6] = {"shirt", "tie", "jacket", "belt", "trousers", "shoes"};
    int dep[][2] = {{0,1},{1,2},{0,3},{3,2},{4,3},{4,5}};            /* a must come before b */
    int indeg[6] = {0}, order[6], cnt = 0, queue[6], h = 0, t = 0;
    for (int i = 0; i < 6; i++) indeg[dep[i][1]]++;
    for (int i = 0; i < 6; i++) if (!indeg[i]) queue[t++] = i;
    while (h < t) { int u = queue[h++]; order[cnt++] = u; for (int i = 0; i < 6; i++) if (dep[i][0] == u && --indeg[dep[i][1]] == 0) queue[t++] = dep[i][1]; }
    printf("  %s: ", cnt == 6 ? "valid order" : "CYCLE detected");
    for (int i = 0; i < cnt; i++) printf("%s%s", name[order[i]], i + 1 < cnt ? " -> " : "\n");
}

int main(void)
{
    printf("=== Dijkstra from vertex 0 ===\n"); dijkstra(0);
    printf("\n=== Bellman-Ford ===\n"); bellman_ford();
    printf("\n=== Floyd-Warshall all-pairs ===\n"); floyd_warshall();
    printf("\n=== Kruskal MST (union-find) ===\n"); kruskal();
    printf("\n=== Prim MST ===\n"); prim();
    printf("\n=== Topological sort (Kahn) ===\n"); topological_sort();
    return 0;
}
