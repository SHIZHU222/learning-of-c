#define _CRT_SECURE_NO_WARNINGS 
//P1160
#include <stdio.h>

#define MAXN 100005

int prv[MAXN];    /* 左边的人 */
int nxt[MAXN];    /* 右边的人 */
int alive[MAXN];  /* 是否还在队列中 */

/* 快速读入 */
static int readInt(void) {
    int c = getchar();
    while (c < '0' || c > '9') c = getchar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x;
}

int main(void) {
    int n = readInt();

    /* 1 号同学先入队 */
    alive[1] = 1;
    prv[1] = 0;
    nxt[1] = 0;
    int head = 1;

    /* 2 ~ n 号依次插入 */
    for (int i = 2; i <= n; i++) {
        int k = readInt();
        int p = readInt();
        alive[i] = 1;

        if (p == 0) {
            /* 插到 k 的左边 */
            int L = prv[k];
            prv[i] = L;
            nxt[i] = k;
            prv[k] = i;
            if (L) {
                nxt[L] = i;
            }
            else {
                head = i;      /* k 原来是队首 */
            }
        }
        else {
            /* 插到 k 的右边 */
            int R = nxt[k];
            nxt[i] = R;
            prv[i] = k;
            nxt[k] = i;
            if (R) {
                prv[R] = i;
            }
        }
    }

    /* 删除操作 */
    int m = readInt();
    for (int t = 0; t < m; t++) {
        int x = readInt();
        if (!alive[x]) continue;   /* 已经不在队列，忽略 */

        alive[x] = 0;
        int L = prv[x];
        int R = nxt[x];

        if (L) {
            nxt[L] = R;
        }
        else {
            head = R;              /* 删的是队首 */
        }
        if (R) {
            prv[R] = L;
        }
    }

    /* 从队首沿 nxt 输出 */
    int first = 1;
    for (int cur = head; cur != 0; cur = nxt[cur]) {
        if (!first) putchar(' ');
        first = 0;
        printf("%d", cur);
    }
    putchar('\n');

    return 0;
}