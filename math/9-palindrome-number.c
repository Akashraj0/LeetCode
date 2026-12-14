/*
 * 9. Palindrome Number | Easy | https://leetcode.com/problems/palindrome-number/
 * Approach: reverse the whole number in a long long and compare it with the input
 * Time: O(log n) | Space: O(1)
 */

bool isPalindrome(int x)
{
    /*
     * Logic:
     *   Case 1 (negative number): return false.
     *   Case 2 (positive number): reverse the number.
     *
     * Return true if the reversed number is the same as the input.
     */
    if (x < 0) {
        return false;
    }

    long long revX = 0, temp = x;

    while (temp > 0) {
        int n = temp % 10;

        revX = revX * 10 + n;
        temp /= 10;
    }

    return x == revX ? true : false;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * The reversed number should be stored in a long long. Reversing a large int
 * (e.g. 2147483647) can overflow an int. This is a common mistake: whenever
 * an arithmetic problem comes up, check the edge cases for data type
 * overflow and use an appropriate data type to handle them.
 *
 * Time complexity: O(log n)
 *   The loop runs once per digit of x, since temp /= 10 removes one digit
 *   per iteration. A number has about log10(x) + 1 digits, so the loop runs
 *   about log10(x) times. The count depends on the number of digits, not the
 *   value: 12321 and 99999 both take 5 iterations. It only goes up by one
 *   when the number grows by a factor of 10 (100000 takes 6).
 */
