//P1918#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

typedef struct {
    int val;
    int idx;
} Node;

Node arr[MAXN];

int cmp(const void* a, const void* b) {
    int x = ((const Node*)a)->val;
    int y = ((const Node*)b)->val;
    return (x > y) - (x < y);
}

int main(void) {
    int n;
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i].val);
        arr[i].idx = i + 1;      /* 位置从 1 开始 */
    }

    qsort(arr, n, sizeof(Node), cmp);

    int q;
    scanf("%d", &q);

    while (q--) {
        int m;
        scanf("%d", &m);

        int lo = 0, hi = n - 1;
        int ans = 0;

        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid].val == m) {
                ans = arr[mid].idx;
                break;
            }
            else if (arr[mid].val < m) {
                lo = mid + 1;
            }
            else {
                hi = mid - 1;
            }
        }

        printf("%d\n", ans);
    }

    return 0;
}