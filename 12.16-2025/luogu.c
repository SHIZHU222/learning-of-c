//P3884
#include <stdio.h>

int n;
int adj[105][105];   /* 邻接矩阵 */
int dep[105];        /* 深度，根为 1 */
int par[105];        /* 父结点 */
int cnt[105];        /* 每层结点数 */
int q[105];

int main(void) {
    scanf("%d", &n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        adj[u][v] = adj[v][u] = 1;   /* 建无向边 */
    }

    int x, y;
    scanf("%d %d", &x, &y);

    /* BFS 求深度与父结点 */
    int head = 0, tail = 0;
    q[tail++] = 1;
    dep[1] = 1;
    par[1] = 0;

    int maxDep = 0;

    while (head < tail) {
        int u = q[head++];
        cnt[dep[u]]++;
        if (dep[u] > maxDep) maxDep = dep[u];

        for (int v = 1; v <= n; v++) {
            if (adj[u][v] && v != par[u]) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                q[tail++] = v;
            }
        }
    }

    /* 宽度 */
    int width = 0;
    for (int d = 1; d <= maxDep; d++) {
        if (cnt[d] > width) width = cnt[d];
    }

    /* 求 LCA */
    int a = x, b = y;
    while (dep[a] > dep[b]) a = par[a];
    while (dep[b] > dep[a]) b = par[b];
    while (a != b) {
        a = par[a];
        b = par[b];
    }
    int lca = a;

    /* 有向距离 */
    int dist = 2 * (dep[x] - dep[lca]) + (dep[y] - dep[lca]);

    printf("%d\n%d\n%d\n", maxDep, width, dist);
    return 0;
}