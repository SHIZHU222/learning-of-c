int firstMissingPositive(int* nums, int numsSize) {
    for (int i = 0; i < numsSize; i++) {
        /* 把 nums[i] 放到它应该在的位置 nums[i]-1 */
        while (nums[i] >= 1 && nums[i] <= numsSize
            && nums[nums[i] - 1] != nums[i]) {
            int idx = nums[i] - 1;
            int t = nums[idx];
            nums[idx] = nums[i];
            nums[i] = t;
        }
    }

    /* 第一个不在正确位置的数，其下标+1 就是缺失的最小正整数 */
    for (int i = 0; i < numsSize; i++) {
        if (nums[i] != i + 1) {
            return i + 1;
        }
    }

    return numsSize + 1;
}