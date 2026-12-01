/*
 * 3300. Minimum Element After Replacement With Digit Sum | Easy | https://leetcode.com/problems/minimum-element-after-replacement-with-digit-sum/
 * Approach: replace each element by its digit sum and track the minimum
 * Time: O(n * d), d = digits per number | Space: O(1)
 */

int minElement(int *nums, int numsSize)
{
    /*
     * Logic: replace each element with the sum of its digits
     * (e.g. 10 -> 1 + 0 = 1), then return the minimum of those sums.
     */
    int min = INT_MAX;

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i], sum = 0;

        while (num > 0) {
            sum += num % 10;
            num = num / 10;
        }

        min = sum < min ? sum : min;
    }

    return min;
}
