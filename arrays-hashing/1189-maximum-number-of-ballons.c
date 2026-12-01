/*
 * 1189. Maximum Number of Balloons | Easy | https://leetcode.com/problems/maximum-number-of-balloons/
 * Approach: count letter frequencies, then take the minimum over b, a, l/2, o/2, n
 * Time: O(n) | Space: O(1)
 */

#define FREQ_TABLE_SIZE 26

int maxNumberOfBalloons(char *text)
{
    /*
     * Logic: find the frequency of every character in the text, then return
     * the minimum count among the characters of "balloon". 'l' and 'o' appear
     * twice in the word, so their counts are halved.
     */
    int freq[FREQ_TABLE_SIZE] = {0}, ind = 0, min = INT_MAX;

    while (text[ind] != '\0') {
        freq[text[ind++] - 'a']++;
    }

    min = (freq['b' - 'a'] < min) ? freq['b' - 'a'] : min;

    min = (freq['a' - 'a'] < min) ? freq['a' - 'a'] : min;

    min = ((freq['l' - 'a'] / 2) < min) ? (freq['l' - 'a'] / 2) : min;

    min = ((freq['o' - 'a'] / 2) < min) ? (freq['o' - 'a'] / 2) : min;

    min = (freq['n' - 'a'] < min) ? freq['n' - 'a'] : min;

    return min;
}
