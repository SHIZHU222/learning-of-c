//P1030
#include <stdio.h>
#include <string.h>

char inOrder[30];     /* 中序遍历 */
char postOrder[30];   /* 后序遍历 */

void solve(int inL, int inR, int postL, int postR) {
    if (inL > inR) return;

    char root = postOrder[postR];     /* 后序最后一个是根 */
    putchar(root);                    /* 先序先输出根 */

    /* 在中序中找到根 */
    int pos = inL;
    while (inOrder[pos] != root) pos++;

    int leftSize = pos - inL;         /* 左子树结点数 */

    solve(inL, pos - 1, postL, postL + leftSize - 1);           /* 左子树 */
    solve(pos + 1, inR, postL + leftSize, postR - 1);           /* 右子树 */
}

int main(void) {
    scanf("%s", inOrder);
    scanf("%s", postOrder);

    int n = (int)strlen(inOrder);
    solve(0, n - 1, 0, n - 1);

    putchar('\n');
    return 0;
}