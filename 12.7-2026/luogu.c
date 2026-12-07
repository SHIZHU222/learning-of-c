#define _CRT_SECURE_NO_WARNINGS 
//P4715
#include <stdio.h>

int val[130];   /* 当前每个位置国家的能力值 */
int id[130];    /* 当前每个位置国家的编号 */

int main(void) {
    int n;
    scanf("%d", &n);

    int sz = 1 << n;               /* 国家总数 = 2^n */

    for (int i = 0; i < sz; i++) {
        scanf("%d", &val[i]);
        id[i] = i + 1;             /* 编号从 1 开始 */
    }

    /* 模拟到只剩 2 个国家（决赛） */
    while (sz > 2) {
        int nsz = sz / 2;
        for (int i = 0; i < nsz; i++) {
            if (val[2 * i] > val[2 * i + 1]) {
                val[i] = val[2 * i];
                id[i] = id[2 * i];
            }
            else {
                val[i] = val[2 * i + 1];
                id[i] = id[2 * i + 1];
            }
        }
        sz = nsz;
    }

    /* 决赛：能力低的为亚军 */
    int runnerUp = (val[0] > val[1]) ? id[1] : id[0];
    printf("%d\n", runnerUp);

    return 0;
}