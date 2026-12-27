//P1612
#include <stdio.h>

#define MAXB 100005

int parent[MAXB];
int sz[MAXB];
int composite[MAXB];   /* composite[i] = 1 表示 i 是合数 */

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
    int a, b, p;
    scanf("%d %d %d", &a, &b, &p);

    for (int i = 0; i <= b; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    /* 筛出合数 */
    for (int i = 2; (long long)i * i <= b; i++) {
        if (!composite[i]) {
            for (int j = i * i; j <= b; j += i) {
                composite[j] = 1;
            }
        }
    }

    /* 对每个 >= p 的质数 q，合并它在 [a,b] 内的所有倍数 */
    for (int q = p; q <= b; q++) {
        if (composite[q]) continue;

        int first = ((a + q - 1) / q) * q;   /* [a,b] 内第一个 q 的倍数 */
        if (first > b) continue;

        for (int j = first + q; j <= b; j += q) {
            unite(first, j);
        }
    }

    /* 统计根的数量 */
    int ans = 0;
    for (int i = a; i <= b; i++) {
        if (find(i) == i) ans++;
    }

    printf("%d\n", ans);
    return 0;
}