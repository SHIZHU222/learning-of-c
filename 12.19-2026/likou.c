//P1536
#include <stdio.h>

#define MAXN 1005

int parent[MAXN];
int sz[MAXN];

int find(int x) {
    while (x != parent[x]) {
        parent[x] = parent[parent[x]];   /* 路径减半 */
        x = parent[x];
    }
    return x;
}

int main(void) {
    int n, m;

    while (scanf("%d", &n) == 1 && n != 0) {
        scanf("%d", &m);

        for (int i = 1; i <= n; i++) {
            parent[i] = i;
            sz[i] = 1;
        }

        int comps = n;   /* 初始连通块数量 */

        for (int i = 0; i < m; i++) {
            int a, b;
            scanf("%d %d", &a, &b);

            int ra = find(a);
            int rb = find(b);

            if (ra != rb) {
                if (sz[ra] < sz[rb]) {
                    int t = ra;
                    ra = rb;
                    rb = t;
                }
                parent[rb] = ra;
                sz[ra] += sz[rb];
                comps--;
            }
        }

        printf("%d\n", comps - 1);
    }

    return 0;
}