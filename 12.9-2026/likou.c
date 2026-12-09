
#define _CRT_SECURE_NO_WARNINGS 
#include <stdlib.h>

int largestRectangleArea(int* heights, int heightsSize) {
    int n = heightsSize;
    int* st = (int*)malloc(sizeof(int) * (n + 1));   /* 单调栈，存下标 */
    int top = 0;
    int best = 0;

    /* i == n 时 cur = 0，相当于末尾哨兵 */
    for (int i = 0; i <= n; i++) {
        int cur = (i < n) ? heights[i] : 0;

        while (top > 0 && heights[st[top - 1]] >= cur) {
            int h = heights[st[top - 1]];
            top--;

            /* 弹出后栈顶就是左边第一个更矮的柱子 */
            int left = (top > 0) ? st[top - 1] : -1;
            int width = i - left - 1;

            int area = h * width;
            if (area > best) best = area;
        }

        st[top++] = i;
    }

    free(st);
    return best;
}