#define _CRT_SECURE_NO_WARNINGS 
long long C(int n, int k) {
    long long res = 1;
    if (k > n - k) k = n - k;       // 取较小者减少计算
    for (int i = 0; i < k; i++)
        res = res * (n - i) / (i + 1);
    return res;
}

int uniquePaths(int m, int n) {
    return (int)C(m + n - 2, m - 1);
}