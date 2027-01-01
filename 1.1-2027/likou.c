#include <string.h>
#include <stdlib.h>

int longestValidParentheses(char* s) {
    int n = (int)strlen(s);

    int* st = (int*)malloc(sizeof(int) * (n + 1));
    int top = 0;

    st[top++] = -1;      /* 边界哨兵 */

    int best = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            st[top++] = i;
        }
        else {
            top--;               /* 弹出栈顶（匹配或哨兵） */

            if (top == 0) {
                st[top++] = i;   /* 无匹配左括号，当前位置成为新边界 */
            }
            else {
                int len = i - st[top - 1];
                if (len > best) best = len;
            }
        }
    }

    free(st);
    return best;
}