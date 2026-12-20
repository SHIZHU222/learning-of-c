//P3370
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXN 10005

unsigned long long h[MAXN];
char s[1505];

int cmp(const void* a, const void* b) {
    unsigned long long x = *(const unsigned long long*)a;
    unsigned long long y = *(const unsigned long long*)b;
    return (x > y) - (x < y);
}

int main(void) {
    int n;
    scanf("%d", &n);

    const unsigned long long BASE = 131;   /* 质数基数 */

    for (int i = 0; i < n; i++) {
        scanf("%s", s);

        unsigned long long hh = 0;
        for (int j = 0; s[j] != '\0'; j++) {
            hh = hh * BASE + (unsigned char)s[j];
        }
        h[i] = hh;
    }

    qsort(h, n, sizeof(unsigned long long), cmp);

    int ans = 1;
    for (int i = 1; i < n; i++) {
        if (h[i] != h[i - 1]) ans++;
    }

    printf("%d\n", ans);
    return 0;
}