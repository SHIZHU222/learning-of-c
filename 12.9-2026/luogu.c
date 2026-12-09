#define _CRT_SECURE_NO_WARNINGS 
//P4913
#include <stdio.h>

#define MAXN 1000005

int lc[MAXN], rc[MAXN];
int q[MAXN];          /* 队列：每个结点最多入队一次 */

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

    for (int i = 1; i <= n; i++) {
        lc[i] = readInt();
        rc[i] = readInt();
    }

    int head = 0, tail = 0;
    q[tail++] = 1;        /* 根结点编号为 1 */
    int depth = 0;

    while (head < tail) {
        depth++;                 /* 进入新的一层 */
        int levelEnd = tail;     /* 当前层结束位置 */

        while (head < levelEnd) {
            int u = q[head++];

            if (lc[u]) q[tail++] = lc[u];
            if (rc[u]) q[tail++] = rc[u];
        }
    }

    printf("%d\n", depth);
    return 0;
}