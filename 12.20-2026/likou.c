#include <stdlib.h>

int* longestObstacleCourseAtEachPosition(int* obstacles, int obstaclesSize, int* returnSize) {
    int* ans = (int*)malloc(sizeof(int) * obstaclesSize);
    int* tails = (int*)malloc(sizeof(int) * obstaclesSize);
    int len = 0;

    for (int i = 0; i < obstaclesSize; i++) {
        int x = obstacles[i];

        /* 找第一个严格大于 x 的位置（upper_bound） */
        int lo = 0, hi = len;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] <= x) lo = mid + 1;
            else hi = mid;
        }

        tails[lo] = x;
        if (lo == len) len++;

        ans[i] = lo + 1;
    }

    free(tails);
    *returnSize = obstaclesSize;
    return ans;
}