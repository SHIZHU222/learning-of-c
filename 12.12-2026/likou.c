#include <stdlib.h>

int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (numsSize - k + 1));
    int* dq = (int*)malloc(sizeof(int) * numsSize);   /* 存下标 */
    int head = 0, tail = 0;   /* 队列区间 [head, tail) */
    int cnt = 0;

    for (int i = 0; i < numsSize; i++) {
        /* 队尾弹出所有不大于当前值的元素 */
        while (head < tail && nums[dq[tail - 1]] <= nums[i]) {
            tail--;
        }

        dq[tail++] = i;

        /* 队首滑出窗口则弹出 */
        if (dq[head] <= i - k) {
            head++;
        }

        /* 窗口已形成 */
        if (i >= k - 1) {
            res[cnt++] = nums[dq[head]];
        }
    }

    *returnSize = cnt;
    free(dq);
    return res;
}