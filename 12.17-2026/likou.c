#include <limits.h>

double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    /* 保证 nums1 是较短的数组 */
    if (nums1Size > nums2Size) {
        int* tmp = nums1;
        nums1 = nums2;
        nums2 = tmp;

        int t = nums1Size;
        nums1Size = nums2Size;
        nums2Size = t;
    }

    int m = nums1Size;
    int n = nums2Size;
    int half = (m + n + 1) / 2;

    int lo = 0, hi = m;

    while (lo <= hi) {
        int i = lo + (hi - lo) / 2;
        int j = half - i;

        /* 边界用 ±∞ 代替 */
        int aL = (i > 0) ? nums1[i - 1] : INT_MIN;
        int aR = (i < m) ? nums1[i] : INT_MAX;
        int bL = (j > 0) ? nums2[j - 1] : INT_MIN;
        int bR = (j < n) ? nums2[j] : INT_MAX;

        if (aL <= bR && bL <= aR) {
            /* 找到正确划分 */
            if ((m + n) % 2 == 1) {
                return (double)(aL > bL ? aL : bL);
            }
            else {
                int leftMax = aL > bL ? aL : bL;
                int rightMin = aR < bR ? aR : bR;
                return (double)(leftMax + rightMin) / 2.0;
            }
        }
        else if (aL > bR) {
            hi = i - 1;      /* nums1 左边取多了 */
        }
        else {
            lo = i + 1;      /* nums1 左边取少了 */
        }
    }

    return 0.0;   /* 不会走到这里 */
}