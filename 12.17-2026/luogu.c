//P1185
#include <stdio.h>
#include <string.h>

#define MAXR 780
#define MAXC 1545

char grid[MAXR][MAXC];

int delMark[12][1024];    /* 输入直接删除的结点 */
int removed[12][1024];    /* 最终被删除（含祖先被删） */
int col[12][1024];        /* 每个结点的列坐标（0 基） */
int rowPos[12];           /* 每层所在的行坐标（0 基） */

int main(void) {
    int m, n;
    scanf("%d %d", &m, &n);

    for (int t = 0; t < n; t++) {
        int i, j;
        scanf("%d %d", &i, &j);
        delMark[i][j] = 1;
    }

    int rows = 3 * (1 << (m - 2));
    int cols = 3 * (1 << (m - 1)) - 1;

    /* 1. 传播删除标记（结点自身或祖先被删） */
    for (int i = 1; i <= m; i++) {
        int cnt = 1 << (i - 1);
        for (int j = 1; j <= cnt; j++) {
            removed[i][j] = delMark[i][j]
                || (i > 1 && removed[i - 1][(j + 1) / 2]);
        }
    }

    /* 2. 从下往上计算列坐标 */
    int lastCnt = 1 << (m - 1);
    for (int j = 0; j < lastCnt; j++) {
        col[m][j] = 6 * (j / 2) + 4 * (j % 2);
    }
    for (int i = m - 1; i >= 1; i--) {
        int cnt = 1 << (i - 1);
        for (int j = 0; j < cnt; j++) {
            col[i][j] = (col[i + 1][2 * j] + col[i + 1][2 * j + 1]) / 2;
        }
    }

    /* 3. 计算各层行坐标 */
    rowPos[1] = 0;
    for (int i = 1; i < m; i++) {
        int delta;
        if (i == m - 1) delta = 2;
        else delta = 3 * (1 << (m - i - 2));
        rowPos[i + 1] = rowPos[i] + delta;
    }

    /* 4. 初始化为空格 */
    memset(grid, ' ', sizeof(grid));

    /* 5. 放结点 */
    for (int i = 1; i <= m; i++) {
        int cnt = 1 << (i - 1);
        for (int j = 0; j < cnt; j++) {
            if (!removed[i][j + 1]) {
                grid[rowPos[i]][col[i][j]] = 'o';
            }
        }
    }

    /* 6. 画斜线 */
    for (int i = 1; i < m; i++) {
        int cnt = 1 << (i - 1);
        for (int j = 0; j < cnt; j++) {
            if (removed[i][j + 1]) continue;

            int rp = rowPos[i];
            int cp = col[i][j];
            int steps = rowPos[i + 1] - rp;

            for (int child = 0; child < 2; child++) {
                int cj = 2 * j + child;
                if (removed[i + 1][cj + 1]) continue;  /* 子树被删，不画边 */

                int cc = col[i + 1][cj];
                char ch = (cc > cp) ? '\\' : '/';
                int dir = (cc > cp) ? 1 : -1;

                for (int k = 1; k < steps; k++) {
                    grid[rp + k][cp + dir * k] = ch;
                }
            }
        }
    }

    /* 7. 输出完整网格 */
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            putchar(grid[r][c]);
        }
        putchar('\n');
    }

    return 0;
}