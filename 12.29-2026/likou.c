#include <stdlib.h>
#include <string.h>

static int N;
static int* cols, * diag1, * diag2;
static char*** res;
static int resCnt, resCap;
static int* colSizes;

/* 把当前棋盘复制一份加入结果 */
static void addSolution(char** board) {
    if (resCnt == resCap) {
        resCap = resCap ? resCap * 2 : 16;
        res = (char***)realloc(res, sizeof(char**) * resCap);
        colSizes = (int*)realloc(colSizes, sizeof(int) * resCap);
    }

    char** copy = (char**)malloc(sizeof(char*) * N);
    for (int i = 0; i < N; i++) {
        copy[i] = (char*)malloc(N + 1);
        memcpy(copy[i], board[i], N + 1);
    }

    res[resCnt] = copy;
    colSizes[resCnt] = N;
    resCnt++;
}

static void backtrack(int row, char** board) {
    if (row == N) {
        addSolution(board);
        return;
    }

    for (int c = 0; c < N; c++) {
        int d1 = row - c + N - 1;
        int d2 = row + c;

        if (cols[c] || diag1[d1] || diag2[d2]) continue;

        cols[c] = diag1[d1] = diag2[d2] = 1;
        board[row][c] = 'Q';

        backtrack(row + 1, board);

        board[row][c] = '.';
        cols[c] = diag1[d1] = diag2[d2] = 0;
    }
}

char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes) {
    N = n;
    cols = (int*)calloc(n, sizeof(int));
    diag1 = (int*)calloc(2 * n - 1, sizeof(int));
    diag2 = (int*)calloc(2 * n - 1, sizeof(int));
    res = NULL;
    resCnt = 0;
    resCap = 0;
    colSizes = NULL;

    /* 初始化空棋盘 */
    char** board = (char**)malloc(sizeof(char*) * n);
    for (int i = 0; i < n; i++) {
        board[i] = (char*)malloc(n + 1);
        memset(board[i], '.', n);
        board[i][n] = '\0';
    }

    backtrack(0, board);

    /* 释放模板棋盘和标记数组 */
    for (int i = 0; i < n; i++) free(board[i]);
    free(board);
    free(cols);
    free(diag1);
    free(diag2);

    *returnSize = resCnt;
    *returnColumnSizes = colSizes;
    return res;
}