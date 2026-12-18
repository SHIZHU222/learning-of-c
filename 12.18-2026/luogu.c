//P1151
#include <stdio.h>

#define MAXN 5005

int parent[MAXN];
int sz[MAXN];        /* 集合大小，用于按大小合并 */

int find(int x) {
    while (x != parent[x]) {
        parent[x] = parent[parent[x]];   /* 路径减半压缩 */
        x = parent[x];
    }
    return x;
}

int main(void) {
    int n, m, p;
    scanf("%d %d %d", &n, &m, &p);

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    /* 合并 m 对亲戚关系 */
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);

        int ra = find(a);
        int rb = find(b);

        if (ra != rb) {
            if (sz[ra] < sz[rb]) {       /* 保证小集合挂到大集合 */
                int t = ra;
                ra = rb;
                rb = t;
            }
            parent[rb] = ra;
            sz[ra] += sz[rb];
        }
    }

    /* 处理 p 次询问 */
    for (int i = 0; i < p; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        puts(find(a) == find(b) ? "Yes" : "No");
    }

    return 0;
}