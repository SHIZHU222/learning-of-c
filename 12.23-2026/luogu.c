//P5650
#include <stdio.h>
#include <stdlib.h>

#define MAXM 100005

int m;
int opType[MAXM], opX[MAXM];
int coords[MAXM];
int uniqN;
int bit[MAXM];        /* 树状数组，维护存在性 */
int present[MAXM];    /* present[r]：排名 r 的木材是否存在 */

int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

/* 第一个 >= x 的下标（0 基） */
int lowerBound(int x) {
    int lo = 0, hi = uniqN;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (coords[mid] < x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

/* 第一个 > x 的下标（0 基） */
int upperBound(int x) {
    int lo = 0, hi = uniqN;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (coords[mid] <= x) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

void bitAdd(int i, int v) {
    for (; i <= uniqN; i += i & -i) bit[i] += v;
}

int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

/* 第 k 小的元素（k 从 1 开始），返回 1 基排名 */
int bitKth(int k) {
    int pos = 0;
    int step = 1;
    while ((step << 1) <= uniqN) step <<= 1;
    for (; step > 0; step >>= 1) {
        int nxt = pos + step;
        if (nxt <= uniqN && bit[nxt] < k) {
            pos = nxt;
            k -= bit[nxt];
        }
    }
    return pos + 1;
}

int main(void) {
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        scanf("%d %d", &opType[i], &opX[i]);
        coords[i] = opX[i];
    }

    /* 离散化 */
    qsort(coords, m, sizeof(int), cmpInt);
    uniqN = 0;
    for (int i = 0; i < m; i++) {
        if (i == 0 || coords[i] != coords[i - 1]) {
            coords[uniqN++] = coords[i];
        }
    }

    int total = 0;   /* 当前仓库中木材数量 */

    for (int i = 0; i < m; i++) {
        int x = opX[i];

        if (opType[i] == 1) {
            /* 进货 */
            int r = lowerBound(x) + 1;
            if (present[r]) {
                puts("Already Exist");
            }
            else {
                present[r] = 1;
                bitAdd(r, 1);
                total++;
            }
        }
        else {
            /* 出货 */
            if (total == 0) {
                puts("Empty");
                continue;
            }

            int lb = lowerBound(x);   /* coords 中 < x 的个数 */
            int ub = upperBound(x);   /* coords 中 <= x 的个数 */

            int countLT = bitSum(lb); /* 现存 < x 的个数 */
            int countLE = bitSum(ub); /* 现存 <= x 的个数 */

            int hasPred = (countLE > 0);
            int hasSucc = (countLT < total);

            int predRank = hasPred ? bitKth(countLE) : -1;
            int succRank = hasSucc ? bitKth(countLT + 1) : -1;

            int chosenRank;

            if (hasPred && !hasSucc) {
                chosenRank = predRank;
            }
            else if (!hasPred && hasSucc) {
                chosenRank = succRank;
            }
            else {
                int pv = coords[predRank - 1];
                int sv = coords[succRank - 1];
                if (x - pv <= sv - x) chosenRank = predRank;  /* 距离相等取较短 */
                else chosenRank = succRank;
            }

            printf("%d\n", coords[chosenRank - 1]);

            present[chosenRank] = 0;
            bitAdd(chosenRank, -1);
            total--;
        }
    }

    return 0;
}