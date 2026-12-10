#define _CRT_SECURE_NO_WARNINGS 
#include <stdlib.h>

int countGoodStrings(int low, int high, int zero, int one) {
    const int MOD = 1000000007;

    int* dp = (int*)calloc(high + 1, sizeof(int));
    dp[0] = 1;

    long long ans = (low == 0) ? 1 : 0;   /* 若 low 可能为 0，空串也是好串 */

    for (int i = 1; i <= high; i++) {
        long long ways = 0;
        if (i >= zero) ways += dp[i - zero];
        if (i >= one)  ways += dp[i - one];

        dp[i] = (int)(ways % MOD);

        if (i >= low) {
            ans += dp[i];
            if (ans >= MOD) ans %= MOD;
        }
    }

    free(dp);
    return (int)(ans % MOD);
}