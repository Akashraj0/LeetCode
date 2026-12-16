/*
 * 5. Longest Palindromic Substring | Medium | https://leetcode.com/problems/longest-palindromic-substring/
 * Approach: expand around each index for both odd and even length centers, keep the longest
 * Time: O(n^2) | Space: O(1) extra (O(n) for the returned string)
 */

char *longestPalindrome(char *s)
{
    int len = strlen(s), ind = 0, l = 0, r = 0, rr = 0, rl = 0;

    while (ind < len) {
        /* Early exit */
        if ((len - ind / 2) < (rr - l + 1) / 2) {
            break;
        }

        /* Even length substring */
        l = ind, r = ind + 1;
        while (l >= 0 && r < len && s[l] == s[r]) {
            if (rr - rl < r - l) {
                rr = r;
                rl = l;
            }
            l--;
            r++;
        }

        /* Odd length substring */
        l = ind, r = ind;
        while (l >= 0 && r < len && s[l] == s[r]) {
            if (rr - rl < r - l) {
                rr = r;
                rl = l;
            }
            l--;
            r++;
        }

        ind++;
    }

    int res_len = rr - rl;

    char *res = malloc(sizeof(char) * (res_len + 2));

    ind = 0;

    printf("rl %d rr %d", rl, rr);
    for (; rl <= rr; rl++) {
        res[ind++] = s[rl];
    }
    res[ind] = '\0';

    return res;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * My approach (expand around center):
 *   Traverse each index and expand to both the left and the right. While
 *   s[l] == s[r] the substring is a palindrome; compare its length with the
 *   longest one stored so far and replace it if the current one is larger.
 *   Two inner passes are needed per index: one for odd length substrings
 *   (center on one character) and one for even length substrings (center
 *   between two characters).
 *
 * Another solution I read (interesting, but not my basic logic):
 *   It also uses two pointers for the inner pass, but the pass logic is the
 *   same for odd and even length substrings:
 *     1st pass: skip over consecutive identical characters
 *               (increment r while s[r] == s[l]).
 *     2nd pass: compare the characters on the left and right of that block,
 *               expanding outwards, then compare the substring length.
 *   It also exits early when (n - ind) / 2 < maxlen / 2, since no longer
 *   palindrome can be found from the remaining characters.
 *
 *   It is a good solution, but I couldn't have come up with it from the given
 *   examples and my mental model of a palindrome, so I'm not keeping it as my
 *   basic logic. It is still good to know out-of-the-box logic.
 */
