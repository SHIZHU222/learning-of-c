#define _CRT_SECURE_NO_WARNINGS 
int findDuplicate(int* nums, int numsSize) {
    int slow = nums[0];
    int fast = nums[0];

    /* 第一阶段：找到相遇点 */
    do {
        slow = nums[slow];            /* 走一步 */
        fast = nums[nums[fast]];      /* 走两步 */
    } while (slow != fast);

    /* 第二阶段：找环的入口（重复的数） */
    slow = nums[0];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }

    return slow;
}