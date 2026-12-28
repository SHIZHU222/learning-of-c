//P1892
#include <stdio.h>

#define MAXN 1005

int parent[MAXN];
int sz[MAXN];
int enemy[MAXN];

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

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
        enemy[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        char op;
        int p, q;
        scanf(" %c %d %d", &op, &p, &q);

        if (op == 'F') {
            unite(p, q);
        }
        else {
            /* p 的敌人和 q 是朋友 */
            if (enemy[p]) unite(enemy[p], q);
            else enemy[p] = q;

            /* q 的敌人和 p 是朋友 */
            if (enemy[q]) unite(enemy[q], p);
            else enemy[q] = p;
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (find(i) == i) ans++;
    }

    printf("%d\n", ans);
    return 0;
}