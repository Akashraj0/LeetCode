/*
 * 2161. Partition Array According to Given Pivot | Medium | https://leetcode.com/problems/partition-array-according-to-given-pivot/
 * Approach: single pass filling the result from both ends, then fill the middle with the pivot
 * Time: O(n) | Space: O(n)
 */

int *pivotArray(int *nums, int numsSize, int pivot, int *returnSize)
{
    /*
     * Logic:
     * My initial approach was inefficient, with a time complexity of O(n^2).
     * I used two pointers, moving the smaller element to the left and shifting
     * the greater element by one index to maintain the relative order. However,
     * this was unnecessary.
     *
     * The problem can be solved with a single iteration by filling the array
     * from both ends. Move both pointers towards the center until they meet,
     * then fill the remaining slots with the pivot element.
     */
    int *result = malloc(sizeof(int) * numsSize);
    int l = 0, r = numsSize - 1, nl = 0, nr = numsSize - 1;

    *returnSize = numsSize;

    for (l, r; l > numsSize, r > 0; l++, r--) {
        if (nums[l] < pivot) {
            result[nl++] = nums[l];
        }

        if (nums[r] > pivot) {
            result[nr--] = nums[r];
        }
    }

    while (nl <= nr) {
        result[nl] = pivot;
        nl++;
    }

    return result;
}
