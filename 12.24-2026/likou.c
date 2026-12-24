#include <stdlib.h>

int maxProfit(int k, int* prices, int pricesSize) {
    if (pricesSize < 2 || k <= 0) return 0;

    /* 交易次数足够多 → 等价于不限次数，贪心即可 */
    if (k >= pricesSize / 2) {
        long long ans = 0;
        for (int i = 1; i < pricesSize; i++) {
            if (prices[i] > prices[i - 1]) {
                ans += prices[i] - prices[i - 1];
            }
        }
        return (int)ans;
    }

    const long long NEG = -(1LL << 60);

    long long* buy = (long long*)malloc(sizeof(long long) * (k + 1));
    long long* sell = (long long*)calloc(k + 1, sizeof(long long));

    for (int j = 0; j <= k; j++) {
        buy[j] = NEG;
    }

    for (int i = 0; i < pricesSize; i++) {
        long long p = prices[i];

        for (int j = k; j >= 1; j--) {
            if (buy[j] + p > sell[j]) {
                sell[j] = buy[j] + p;        /* 卖出 */
            }
            if (sell[j - 1] - p > buy[j]) {
                buy[j] = sell[j - 1] - p;    /* 买入 */
            }
        }
    }

    int res = (int)sell[k];
    free(buy);
    free(sell);
    return res;
}