#define _CRT_SECURE_NO_WARNINGS 
//P1005
#include <stdio.h>
#include <string.h>

#define BASE 1000000000   /* 1e9 进制 */
#define MAXD 12           /* 足够存到 1e108，本题最多约 1e31 */

typedef struct {
    int len;              /* 位数（limb 数） */
    int d[MAXD];          /* d[0] 是最低位 */
} Big;

Big f[85][85];
Big pw[85];
Big total;
Big tmpL, tmpR;

void bigFromInt(Big* a, int v) {
    a->len = 0;
    if (v == 0) {
        a->len = 1;
        a->d[0] = 0;
        return;
    }
    while (v > 0) {
        a->d[a->len++] = v % BASE;
        v /= BASE;
    }
}

void bigCopy(Big* dst, const Big* src) {
    dst->len = src->len;
    for (int i = 0; i < src->len; i++) dst->d[i] = src->d[i];
}

/* a = a * k，k 为较小的非负整数 */
void bigMulSmall(Big* a, long long k) {
    if (k == 0) {
        a->len = 1;
        a->d[0] = 0;
        return;
    }
    long long carry = 0;
    for (int i = 0; i < a->len; i++) {
        long long cur = (long long)a->d[i] * k + carry;
        a->d[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    while (carry > 0) {
        a->d[a->len++] = (int)(carry % BASE);
        carry /= BASE;
    }
}

/* res = a + b，允许 res 与 a 或 b 是同一对象 */
void bigAdd(Big* res, const Big* a, const Big* b) {
    int len = a->len > b->len ? a->len : b->len;
    long long carry = 0;
    for (int i = 0; i < len; i++) {
        long long cur = carry
            + (i < a->len ? a->d[i] : 0)
            + (i < b->len ? b->d[i] : 0);
        res->d[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    if (carry > 0) res->d[len++] = (int)carry;
    res->len = len;
}

int bigCmp(const Big* a, const Big* b) {
    if (a->len != b->len) return a->len > b->len ? 1 : -1;
    for (int i = a->len - 1; i >= 0; i--) {
        if (a->d[i] != b->d[i]) return a->d[i] > b->d[i] ? 1 : -1;
    }
    return 0;
}

void bigPrint(const Big* a) {
    printf("%d", a->d[a->len - 1]);
    for (int i = a->len - 2; i >= 0; i--) {
        printf("%09d", a->d[i]);
    }
}

int main(void) {
    int n, m;
    scanf("%d %d", &n, &m);

    /* pw[i] = 2^i */
    bigFromInt(&pw[0], 1);
    for (int i = 1; i <= m; i++) {
        bigCopy(&pw[i], &pw[i - 1]);
        bigMulSmall(&pw[i], 2);
    }

    bigFromInt(&total, 0);

    int a[85];

    for (int row = 0; row < n; row++) {
        for (int j = 1; j <= m; j++) {
            scanf("%d", &a[j]);
        }

        /* 边界：长度 1，权重 2^m */
        for (int i = 1; i <= m; i++) {
            bigCopy(&f[i][i], &pw[m]);
            bigMulSmall(&f[i][i], a[i]);
        }

        for (int len = 2; len <= m; len++) {
            int w = m - len + 1;      /* 当前这一步的权重指数 */
            for (int l = 1; l + len - 1 <= m; l++) {
                int r = l + len - 1;

                /* 取左端 a[l] */
                bigCopy(&tmpL, &pw[w]);
                bigMulSmall(&tmpL, a[l]);
                bigAdd(&tmpL, &tmpL, &f[l + 1][r]);

                /* 取右端 a[r] */
                bigCopy(&tmpR, &pw[w]);
                bigMulSmall(&tmpR, a[r]);
                bigAdd(&tmpR, &tmpR, &f[l][r - 1]);

                if (bigCmp(&tmpL, &tmpR) >= 0)
                    bigCopy(&f[l][r], &tmpL);
                else
                    bigCopy(&f[l][r], &tmpR);
            }
        }

        bigAdd(&total, &total, &f[1][m]);
    }

    bigPrint(&total);
    putchar('\n');
    return 0;
}