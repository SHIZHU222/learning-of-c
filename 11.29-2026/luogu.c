#define _CRT_SECURE_NO_WARNINGS 
//P1996
#include <stdio.h>

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    int alive[105];
    for (int i = 1; i <= n; i++) {
        alive[i] = 1;
    }

    int pos = 0;   /* 0 表示「第一个人之前」，1 基下标 */

    for (int k = 0; k < n; k++) {
        /* 数 m 个还活着的人 */
        for (int s = 0; s < m; s++) {
            do {
                pos = pos % n + 1;   /* 环形前进一位 */
            } while (!alive[pos]);    /* 跳过已出列的人 */
        }

        /* 输出出列者 */
        if (k > 0) putchar(' ');
        printf("%d", pos);

        alive[pos] = 0;   /* 出列 */
    }

    putchar('\n');
    return 0;
}