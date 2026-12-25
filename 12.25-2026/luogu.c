//P1525
#include <stdio.h>
#include <stdlib.h>

#define MAXN 20005
#define MAXM 100005

typedef struct {
    int a, b, c;
} Edge;

Edge edges[MAXM];
int parent[2 * MAXN + 5];
int sz[2 * MAXN + 5];

/* 按怨气值降序 */
int cmp(const void* x, const void* y) {
    int cx = ((const Edge*)x)->c;
    int cy = ((const Edge*)y)->c;
    return (cx < cy) - (cx > cy);
}

int find(int x) {
    while (x != parent[x]) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return;
    if (sz[a] < sz[b]) {
        int t = a;
        a = b;
        b = t;
    }
    parent[b] = a;
    sz[a] += sz[b];
}

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &edges[i].a, &edges[i].b, &edges[i].c);
    }

    qsort(edges, m, sizeof(Edge), cmp);

    for (int i = 1; i <= 2 * n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    int ans = 0;

    for (int i = 0; i < m; i++) {
        int a = edges[i].a;
        int b = edges[i].b;
        int c = edges[i].c;

        /* a 和 b 已被迫在同一座监狱 */
        if (find(a) == find(b)) {
            ans = c;
            break;
        }

        /* 强制 a 与 b 在不同监狱 */
        unite(a, b + n);
        unite(b, a + n);
    }

    printf("%d\n", ans);
    return 0;
}