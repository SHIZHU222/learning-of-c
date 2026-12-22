int minInsertions(char* s) {
    int n = (int)strlen(s);
    if (n <= 1) return 0;
    int** f = (int**)calloc(n, sizeof(int*));
    for (int i = 0; i < n; i++) f[i] = (int*)calloc(n, sizeof(int));

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            int j = i + len - 1;
            if (s[i] == s[j]) f[i][j] = f[i + 1][j - 1];
            else {
                int a = f[i + 1][j], b = f[i][j - 1];
                f[i][j] = 1 + (a < b ? a : b);
            }
        }
    }

    int res = f[0][n - 1];
    for (int i = 0; i < n; i++) free(f[i]);
    free(f);
    return res;
}