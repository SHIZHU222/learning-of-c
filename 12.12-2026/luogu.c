//P1364
#include <stdio.h>
#include <string.h>

int n;
int w[105];            /* 每个结点的人口 */
int adj[105][105];     /* 邻接矩阵（无向图） */
int dist[105];
int q[105];

int main(void) {
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        int u, v;
        scanf("%d %d %d", &w[i], &u, &v);

        if (u) {
            adj[i][u] = adj[u][i] = 1;
        }
        if (v) {
            adj[i][v] = adj[v][i] = 1;
        }
    }

    long long best = -1;

    for (int s = 1; s <= n; s++) {
        /* 从 s 出发 BFS 求距离 */
        for (int i = 1; i <= n; i++) dist[i] = -1;

        int head = 0, tail = 0;
        q[tail++] = s;
        dist[s] = 0;

        while (head < tail) {
            int u = q[head++];
            for (int v = 1; v <= n; v++) {
                if (adj[u][v] && dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q[tail++] = v;
                }
            }
        }

        /* 计算总距离 */
        long long sum = 0;
        for (int i = 1; i <= n; i++) {
            sum += (long long)w[i] * dist[i];
        }

        if (best == -1 || sum < best) best = sum;
    }

    printf("%lld\n", best);
    return 0;
}