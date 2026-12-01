#define _CRT_SECURE_NO_WARNINGS 
char* longestPalindrome(char* s) {
    int n = strlen(s), start = 0, maxLen = 1;
    char dp[1005] = { 0 };                        // 布尔型标记

    for (int i = n - 1; i >= 0; i--) {
        for (int j = n - 1; j >= i; j--) {
            if (s[i] == s[j] && (j - i < 3 || dp[j - 1]))
                dp[j] = 1;
            else
                dp[j] = 0;
            if (dp[j] && j - i + 1 > maxLen)
                start = i, maxLen = j - i + 1;
        }
    }
    s[start + maxLen] = '\0';
    return s + start;
}