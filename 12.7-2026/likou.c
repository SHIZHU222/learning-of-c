void nextPermutation(int* nums, int numsSize) {
    /* 1. 从右往左找第一个升序对 */
    int i = numsSize - 2;
    while (i >= 0 && nums[i] >= nums[i + 1]) {
        i--;
    }

    if (i >= 0) {
        /* 2. 从右往左找第一个大于 nums[i] 的数 */
        int j = numsSize - 1;
        while (nums[j] <= nums[i]) {
            j--;
        }

        /* 3. 交换 */
        int t = nums[i];
        nums[i] = nums[j];
        nums[j] = t;
    }

    /* 4. 反转 i+1 到末尾（i = -1 时等价于反转整个数组） */
    int l = i + 1;
    int r = numsSize - 1;
    while (l < r) {
        int t = nums[l];
        nums[l] = nums[r];
        nums[r] = t;
        l++;
        r--;
    }
}
#define _CRT_SECURE_NO_WARNINGS 