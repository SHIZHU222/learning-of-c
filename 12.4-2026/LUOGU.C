#define _CRT_SECURE_NO_WARNINGS 
//P1241
#include <stdio.h>
#include <string.h>

int main(void) {
    char s[105];
    scanf("%s", s);

    int n = (int)strlen(s);
    int matched[105] = { 0 };   /* matched[i] 表示 s[i] 已成功配对 */
    int st[105];              /* 栈：未匹配左括号的下标 */
    int top = 0;

    for (int i = 0; i < n; i++) {
        char c = s[i];

        if (c == '(' || c == '[') {
            st[top++] = i;                 /* 左括号入栈 */
        }
        else {
            if (top > 0) {
                char l = s[st[top - 1]];   /* 最近的未匹配左括号 */
                if ((c == ')' && l == '(') || (c == ']' && l == '[')) {
                    matched[i] = 1;
                    matched[st[top - 1]] = 1;
                    top--;                 /* 配对成功才弹出 */
                }
                /* 类型不匹配：栈顶保留，本右括号未匹配 */
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (matched[i]) {
            putchar(s[i]);
        }
        else if (s[i] == '(') {
            putchar('('); putchar(')');
        }
        else if (s[i] == '[') {
            putchar('['); putchar(']');
        }
        else if (s[i] == ')') {
            putchar('('); putchar(')');
        }
        else {                 /* ']' */
            putchar('['); putchar(']');
        }
    }
    putchar('\n');

    return 0;
}