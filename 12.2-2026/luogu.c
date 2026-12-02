#define _CRT_SECURE_NO_WARNINGS 
//P1540
#include <stdio.h>

int main(void) {
    int m, n;
    scanf("%d %d", &m, &n);

    int inmem[1005] = { 0 };   /* inmem[x] 表示单词 x 是否在内存中 */
    int q[105];              /* 循环队列，容量 m */

    int head = 0;            /* 队首位置 */
    int cnt = 0;             /* 当前内存中的单词数 */
    int ans = 0;             /* 查词典次数 */

    for (int i = 0; i < n; i++) {
        int w;
        scanf("%d", &w);

        if (inmem[w]) {
            continue;        /* 命中，不用查词典 */
        }

        ans++;

        if (cnt == m) {
            /* 内存已满：淘汰队首 */
            int old = q[head];
            inmem[old] = 0;

            q[head] = w;             /* 新单词放在腾出的位置 */
            head = (head + 1) % m;   /* 队首后移 */
        }
        else {
            /* 内存未满：放到队尾 */
            q[(head + cnt) % m] = w;
            cnt++;
        }

        inmem[w] = 1;
    }

    printf("%d\n", ans);
    return 0;
}