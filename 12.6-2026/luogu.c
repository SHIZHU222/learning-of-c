#define _CRT_SECURE_NO_WARNINGS 
//P4387
#include <stdio.h>

#define MAXN 100005

int pushed[MAXN], popped[MAXN], st[MAXN];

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
    int q = readInt();

    while (q--) {
        int n = readInt();

        for (int i = 0; i < n; i++) pushed[i] = readInt();
        for (int i = 0; i < n; i++) popped[i] = readInt();

        int top = 0;   /* 栈内元素个数 */
        int j = 0;     /* poped 中下一个待出栈的位置 */

        for (int i = 0; i < n; i++) {
            st[top++] = pushed[i];              /* 入栈 */

            /* 能弹就连续弹 */
            while (j < n && top > 0 && st[top - 1] == popped[j]) {
                top--;
                j++;
            }
        }

        puts(j == n ? "Yes" : "No");
    }

    return 0;
}