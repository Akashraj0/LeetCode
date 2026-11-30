/*
 * 242. Valid Anagram | Easy | https://leetcode.com/problems/valid-anagram/
 * Approach: count letter frequencies of both strings in 26-slot tables and compare
 * Time: O(n) | Space: O(1)
 */

#define HASH_TABLE_SIZE 26

bool isAnagram(char *s, char *t)
{
    /*
     * Logic: the input strings contain only lowercase letters, and we need
     * to find out whether both strings have identical character counts.
     */
    int lens = strlen(s), lent = strlen(t);

    if (lens != lent) {
        return FALSE;
    }

    int hashs[HASH_TABLE_SIZE] = {0}, hasht[HASH_TABLE_SIZE] = {0};

    for (int i = 0; i < lens; i++) {
        hashs[s[i] - 'a']++;
        hasht[t[i] - 'a']++;
    }

    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (hashs[i] != hasht[i]) {
            return FALSE;
        }
    }

    return TRUE;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * Space is O(1) because the two count tables are a fixed size (26 ints
 * each), no matter how long the input strings are.
 *
 * This holds only because the alphabet is fixed at lowercase a-z. If the
 * strings could contain arbitrary Unicode, a hash map would be needed and
 * the space would grow with the number of distinct characters.
 */
