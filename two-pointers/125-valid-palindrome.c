/*
 * 125. Valid Palindrome | Easy | https://leetcode.com/problems/valid-palindrome/
 * Approach: two pointers from both ends, skipping non-alphanumeric characters and comparing in lowercase
 * Time: O(n) | Space: O(1)
 */

bool isPalindrome(char *s)
{
    int l = 0, r = strlen(s) - 1;

    while (l <= r) {
        /* Skip non-alphanumeric characters on the left */
        while (l < r && !isalnum(s[l])) {
            l++;
        }

        /* Skip non-alphanumeric characters on the right */
        while (r > l && !isalnum(s[r])) {
            r--;
        }

        /* Convert to lowercase while comparing */
        if (tolower(s[l]) != tolower(s[r])) {
            return false;
        }

        l++;
        r--;
    }

    return true;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * The problem's instructions:
 *   1. Convert uppercase letters to lowercase.
 *   2. Remove all non-alphanumeric characters.
 *
 * Initial idea: do one pass to convert the string to lowercase, then skip
 * the non-alphanumeric characters in a second, comparison pass.
 *
 * Better approach: convert each letter to lowercase during the comparison
 * itself, so a single pass is enough.
 *
 * Mistake made: the inner loops that skip non-alphanumeric characters must
 * repeat until an alphanumeric character is reached (a while loop, not a
 * single if check).
 */
