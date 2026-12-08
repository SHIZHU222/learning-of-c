#define _CRT_SECURE_NO_WARNINGS 
//P2234
#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAXN 32775

int b[MAXN];   /* 已出现的营业额，保持升序 */

/* 返回第一个 >= x 的下标，范围 [0, len] */
int lowerBound(int x, int len) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (b[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main(void) {
    int n;
    scanf("%d", &n);

    int x;
    scanf("%d", &x);

    long long ans = x;      /* 第一天的最小波动值 = 当天营业额 */
    b[0] = x;
    int len = 1;

    for (int i = 1; i < n; i++) {
        scanf("%d", &x);

        int pos = lowerBound(x, len);   /* 第一个 >= x 的位置 */
        int best = INT_MAX;

        if (pos < len && b[pos] == x) {
            best = 0;                    /* 已经出现过相同值 */
        }
        else {
            if (pos > 0) {
                int d = x - b[pos - 1];  /* 前驱 */
                if (d < best) best = d;
            }
            if (pos < len) {
                int d = b[pos] - x;      /* 后继 */
                if (d < best) best = d;
            }
        }

        ans += best;

        /* 插入 x，保持升序 */
        memmove(&b[pos + 1], &b[pos], sizeof(int) * (len - pos));
        b[pos] = x;
        len++;
    }

    printf("%lld\n", ans);
    return 0;
}