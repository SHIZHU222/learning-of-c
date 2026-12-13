#include <stdlib.h>
#include <string.h>

char* minWindow(char* s, char* t) {
    int need[128] = { 0 };
    int win[128] = { 0 };
    int required = 0;

    /* 统计 t 中需要的字符 */
    for (int i = 0; t[i] != '\0'; i++) {
        unsigned char c = (unsigned char)t[i];
        if (need[c] == 0) required++;
        need[c]++;
    }

    int m = (int)strlen(s);
    int formed = 0;
    int bestLen = m + 1;
    int bestStart = 0;
    int left = 0;

    for (int right = 0; right < m; right++) {
        unsigned char c = (unsigned char)s[right];
        win[c]++;
        if (need[c] > 0 && win[c] == need[c]) {
            formed++;
        }

        /* 窗口已覆盖 t，尝试收缩左边界 */
        while (formed == required) {
            int len = right - left + 1;
            if (len < bestLen) {
                bestLen = len;
                bestStart = left;
            }

            unsigned char lc = (unsigned char)s[left];
            if (need[lc] > 0 && win[lc] == need[lc]) {
                formed--;          /* 移出后不再满足要求 */
            }
            win[lc]--;
            left++;
        }
    }

    if (bestLen == m + 1) {
        char* empty = (char*)malloc(1);
        empty[0] = '\0';
        return empty;
    }

    char* res = (char*)malloc(bestLen + 1);
    memcpy(res, s + bestStart, bestLen);
    res[bestLen] = '\0';
    return res;
}