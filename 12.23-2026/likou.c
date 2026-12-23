int maxProfit(int* prices, int pricesSize) {
    const long long NEG = -(1LL << 60);

    long long buy1 = NEG, sell1 = 0;
    long long buy2 = NEG, sell2 = 0;

    for (int i = 0; i < pricesSize; i++) {
        long long p = prices[i];

        if (-p > buy1) buy1 = -p;
        if (buy1 + p > sell1) sell1 = buy1 + p;
        if (sell1 - p > buy2) buy2 = sell1 - p;
        if (buy2 + p > sell2) sell2 = buy2 + p;
    }

    return (int)sell2;
}