//P1305
#include <stdio.h>

char lc[128], rc[128];

void preorder(char u) {
    if (u == '*' || u == 0) return;   /* 空结点 */

    putchar(u);                       /* 根 */
    preorder(lc[(int)u]);             /* 左子树 */
    preorder(rc[(int)u]);             /* 右子树 */
}

int main(void) {
    int n;
    scanf("%d", &n);

    char root = 0;

    for (int i = 0; i < n; i++) {
        char a, b, c;
        scanf(" %c %c %c", &a, &b, &c);

        if (i == 0) root = a;         /* 第一行结点为根 */

        lc[(int)a] = b;
        rc[(int)a] = c;
    }

    preorder(root);
    putchar('\n');

    return 0;
}