#define _CRT_SECURE_NO_WARNINGS 
int trap(int* h, int n) {
    if (n == 0) return 0;
    int* lm = (int*)malloc(sizeof(int) * n);
    int* rm = (int*)malloc(sizeof(int) * n);

    lm[0] = h[0];
    for (int i = 1; i < n; i++) lm[i] = h[i] > lm[i - 1] ? h[i] : lm[i - 1];

    rm[n - 1] = h[n - 1];
    for (int i = n - 2; i >= 0; i--) rm[i] = h[i] > rm[i + 1] ? h[i] : rm[i + 1];

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        int level = lm[i] < rm[i] ? lm[i] : rm[i];
        if (level > h[i]) ans += level - h[i];
    }

    free(lm);
    free(rm);
    return (int)ans;
}