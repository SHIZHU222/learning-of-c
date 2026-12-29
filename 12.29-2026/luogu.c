//P1955
#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005
#define MAXC 200005

typedef struct {
    int x, y, e;
} Constraint;

Constraint cons[MAXN];
int coords[MAXC];
int parent[MAXC];
int sz[MAXC];

int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

/* 第一个 >= x 的下标，范围 [0, n] */
int lowerBound(int* arr, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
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
    int t;
    scanf("%d", &t);

    while (t--) {
        int n;
        scanf("%d", &n);

        int total = 0;

        for (int k = 0; k < n; k++) {
            int i, j, e;
            scanf("%d %d %d", &i, &j, &e);
            cons[k].x = i;
            cons[k].y = j;
            cons[k].e = e;
            coords[total++] = i;
            coords[total++] = j;
        }

        /* 排序去重，得到压缩后的坐标 */
        qsort(coords, total, sizeof(int), cmpInt);
        int U = 0;
        for (int k = 0; k < total; k++) {
            if (k == 0 || coords[k] != coords[k - 1]) {
                coords[U++] = coords[k];
            }
        }

        for (int k = 1; k <= U; k++) {
            parent[k] = k;
            sz[k] = 1;
        }

        /* 第一遍：合并所有相等约束 */
        for (int k = 0; k < n; k++) {
            if (cons[k].e == 1) {
                int a = lowerBound(coords, U, cons[k].x) + 1;
                int b = lowerBound(coords, U, cons[k].y) + 1;
                unite(a, b);
            }
        }

        /* 第二遍：检查所有不等约束 */
        int ok = 1;
        for (int k = 0; k < n; k++) {
            if (cons[k].e == 0) {
                int a = lowerBound(coords, U, cons[k].x) + 1;
                int b = lowerBound(coords, U, cons[k].y) + 1;
                if (find(a) == find(b)) {
                    ok = 0;
                    break;
                }
            }
        }

        puts(ok ? "YES" : "NO");
    }

    return 0;
}