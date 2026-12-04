/*
 * 3754. Concatenate Non-Zero Digits and Multiply by Sum I | Easy | https://leetcode.com/problems/concatenate-non-zero-digits-and-multiply-by-sum-i/
 * Approach: walk the digits right to left, rebuild the number from non-zero digits and sum them
 * Time: O(log n) | Space: O(1)
 */

long long sumAndMultiply(int n)
{
    /*
     * Logic: take each digit place of the number and check whether the digit
     * is non-zero. If it is, add it to x at the current place value (tracked
     * by the digit variable) and add it to the sum. If it is zero, skip it.
     * Finally, return x * sum.
     */
    long long x = 0, sum = 0, digit = 1, num = 0;

    while (n > 0) {
        num = n % 10;

        if (num > 0) {
            x   += digit * num;
            sum += num;
            digit *= 10;
        }

        n = n / 10;
    }

    return sum * x;
}
