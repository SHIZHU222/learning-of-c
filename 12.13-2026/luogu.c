#include <stdio.h>
#include <string.h>

char pre[105], post[105];
int pos[256];   /* pos[c] = 字符 c 在后序序列中的下标 */

int main(void) {
    scanf("%s", pre);
    scanf("%s", post);

    int n = (int)strlen(pre);

    for (int i = 0; i < n; i++) {
        pos[(unsigned char)post[i]] = i;
    }

    unsigned long long ans = 1;

    for (int i = 0; i + 1 < n; i++) {
        int j = pos[(unsigned char)pre[i]];
        if (j >= 1 && pre[i + 1] == post[j - 1]) {
            ans <<= 1;   /* 该结点只有一个孩子，方案数 ×2 */
        }
    }

    printf("%llu\n", ans);
    return 0;
}