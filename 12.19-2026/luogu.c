#include <stdlib.h>

/* 宽度升序；宽度相同则高度降序 */
static int cmp(const void* a, const void* b) {
    const int* x = *(const int* const*)a;
    const int* y = *(const int* const*)b;

    if (x[0] != y[0]) return x[0] < y[0] ? -1 : 1;
    if (x[1] != y[1]) return x[1] > y[1] ? -1 : 1;
    return 0;
}

int maxEnvelopes(int** envelopes, int envelopesSize, int* envelopesColSize) {
    if (envelopesSize == 0) return 0;

    qsort(envelopes, envelopesSize, sizeof(int*), cmp);

    int* tails = (int*)malloc(sizeof(int) * envelopesSize);
    int len = 0;

    for (int i = 0; i < envelopesSize; i++) {
        int h = envelopes[i][1];

        /* 在 tails[0..len) 中找第一个 >= h 的位置 */
        int lo = 0, hi = len;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] < h) lo = mid + 1;
            else hi = mid;
        }

        tails[lo] = h;
        if (lo == len) len++;
    }

    free(tails);
    return len;
}