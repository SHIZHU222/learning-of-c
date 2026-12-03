#define _CRT_SECURE_NO_WARNINGS 
//P2058
#include <stdio.h>

#define MAXN 100005
#define MAXK 300005
#define MAXX 100005

int st[MAXN], en[MAXN], tm[MAXN];   /* 每艘船的乘客区间 [st, en) 和到达时间 */
int val[MAXK];                      /* 所有乘客的国籍，按输入顺序连续存放 */
int cnt[MAXX];                      /* 各国籍当前窗口内的人数 */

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

    int total = 0;        /* 已读入的乘客总数 */
    int distinct = 0;     /* 当前窗口内不同国籍数 */
    int leftShip = 0;     /* 窗口最左边的船 */

    for (int i = 0; i < n; i++) {
        int t = readInt();
        int k = readInt();

        tm[i] = t;
        st[i] = total;

        /* 加入本船所有乘客 */
        for (int j = 0; j < k; j++) {
            int x = readInt();
            val[total++] = x;
            if (cnt[x] == 0) distinct++;
            cnt[x]++;
        }

        en[i] = total;

        /* 移出超过 24 小时的船：t_p <= t - 86400 */
        while (tm[leftShip] <= t - 86400) {
            for (int j = st[leftShip]; j < en[leftShip]; j++) {
                int x = val[j];
                cnt[x]--;
                if (cnt[x] == 0) distinct--;
            }
            leftShip++;
        }

        printf("%d\n", distinct);
    }

    return 0;
}