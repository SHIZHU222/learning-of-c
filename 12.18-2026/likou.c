#include <stdlib.h>
#include <string.h>

int numDistinct(char* s, char* t) {
    int m = (int)strlen(s);
    int n = (int)strlen(t);

    long long* dp = (long long*)calloc(n + 1, sizeof(long long));
    dp[0] = 1;

    const long long LIMIT = 2147483648LL;   /* 2^31 */

    for (int i = 0; i < m; i++) {
        for (int j = n; j >= 1; j--) {
            if (s[i] == t[j - 1]) {
                dp[j] += dp[j - 1];
                if (dp[j] > LIMIT) dp[j] = LIMIT;
            }
        }
    }

    int res = (int)dp[n];
    free(dp);
    return res;
}