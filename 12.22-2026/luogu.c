//P3405
#include <stdio.h>

#define STATES 676
#define TOTAL  (STATES * STATES)

int cnt[TOTAL];   /* cnt[c * 676 + s] 表示 (代码 c, 州 s) 的城市个数 */

char name[20], state[5];

/* 把两个大写字母编码成 0..675 */
int id2(const char* s) {
    return (s[0] - 'A') * 26 + (s[1] - 'A');
}

int main(void) {
    int n;
    scanf("%d", &n);

    long long ans = 0;

    for (int i = 0; i < n; i++) {
        scanf("%s %s", name, state);

        int c = id2(name);
        int s = id2(state);

        if (c == s) continue;    /* 代码与州相同，不可能与不同州配对 */

        ans += cnt[s * STATES + c];   /* 之前出现过 (代码 s, 州 c) 的城市 */
        cnt[c * STATES + s]++;        /* 记录当前城市 */
    }

    printf("%lld\n", ans);
    return 0;
}