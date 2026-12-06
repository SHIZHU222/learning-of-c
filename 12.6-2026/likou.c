#define _CRT_SECURE_NO_WARNINGS 
void sortColors(int* nums, int numsSize) {
    int low = 0;
    int mid = 0;
    int high = numsSize - 1;

    while (mid <= high) {
        if (nums[mid] == 0) {
            /* 与 low 交换 */
            int t = nums[low];
            nums[low] = nums[mid];
            nums[mid] = t;
            low++;
            mid++;
        }
        else if (nums[mid] == 1) {
            mid++;
        }
        else {
            /* nums[mid] == 2，与 high 交换，mid 不前进 */
            int t = nums[mid];
            nums[mid] = nums[high];
            nums[high] = t;
            high--;
        }
    }
}