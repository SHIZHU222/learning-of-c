#define _CRT_SECURE_NO_WARNINGS 
//P1827
#include <stdio.h>
#include <string.h>

char inOrder[30];    /* 中序遍历 */
char preOrder[30];   /* 前序遍历 */

/* inL..inR: 当前子树在中序中的区间
   preL..preR: 当前子树在前序中的区间 */
void solve(int inL, int inR, int preL, int preR) {
    if (inL > inR) return;

    char root = preOrder[preL];       /* 前序第一个是根 */

    /* 在中序中找到根的位置 */
    int pos = inL;
    while (inOrder[pos] != root) pos++;

    int leftSize = pos - inL;         /* 左子树结点数 */

    /* 递归左子树 */
    solve(inL, pos - 1, preL + 1, preL + leftSize);
    /* 递归右子树 */
    solve(pos + 1, inR, preL + leftSize + 1, preR);

    putchar(root);                    /* 后序：最后输出根 */
}

int main(void) {
    scanf("%s", inOrder);
    scanf("%s", preOrder);

    int n = (int)strlen(inOrder);
    solve(0, n - 1, 0, n - 1);

    putchar('\n');
    return 0;
}