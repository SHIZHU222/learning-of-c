#define _CRT_SECURE_NO_WARNINGS 
//P5076
#include <stdio.h>
#include <string.h>

#define MAXQ 10005

int a[MAXQ];
int len = 0;

/* 第一个 >= x 的下标 */
int lowerBound(int x) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

/* 第一个 > x 的下标 */
int upperBound(int x) {
    int lo = 0, hi = len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main(void) {
    int q;
    scanf("%d", &q);

    while (q--) {
        int op, x;
        scanf("%d %d", &op, &x);

        if (op == 1) {
            /* 排名 = 小于 x 的个数 + 1 */
            int pos = lowerBound(x);
            printf("%d\n", pos + 1);
        }
        else if (op == 2) {
            /* 第 x 小 */
            printf("%d\n", a[x - 1]);
        }
        else if (op == 3) {
            /* 前驱：小于 x 的最大数 */
            int pos = lowerBound(x) - 1;
            if (pos < 0) printf("-2147483647\n");
            else printf("%d\n", a[pos]);
        }
        else if (op == 4) {
            /* 后继：严格大于 x 的最小数 */
            int pos = upperBound(x);
            if (pos >= len) printf("2147483647\n");
            else printf("%d\n", a[pos]);
        }
        else {
            /* op == 5：插入 x（保证 x 不在集合中） */
            int pos = lowerBound(x);
            memmove(&a[pos + 1], &a[pos], sizeof(int) * (len - pos));
            a[pos] = x;
            len++;
        }
    }

    return 0;
}