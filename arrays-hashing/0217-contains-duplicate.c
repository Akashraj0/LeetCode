/*
 * 217. Contains Duplicate | Easy | https://leetcode.com/problems/contains-duplicate/
 * Approach: open-addressing hash set (load factor <= 0.5); return true on first repeat
 * Time: O(n) | Space: O(n)
 */

/* Returns the smallest power of two that is >= n */
int next_power2(int n)
{
    int p = 1;

    while (p < n) {
        p = p << 1;
    }
    return p;
}

/*
 * Bit-mixing hash (Knuth / Murmur finalizer style)
 * to avoid clustering on sequential keys.
 */
int hash_key(int key, int mask)
{
    /* Shift the higher bits to the lower bits so that the high-bit
       information contributes to the distribution */
    key ^= key >> 16;

    /* Multiply the mixed bits with a large odd constant. Odd, because it
       preserves information (unlike even). 0x85ebca6b is the commonly used
       constant for 32-bit systems */
    key *= 0x85ebca6bU;

    /* Shift and mix the higher bits again */
    key ^= key >> 16;

    /* Mask to table size */
    return key & mask;
}

bool containsDuplicate(int *nums, int numsSize)
{
    /* Logic: if the element already exists in the hash table, return true. */

    /*
     * The load factor is kept at or below 0.5, which leaves more empty slots
     * and a better distribution, so the average lookup can approach O(1).
     */
    int cap = next_power2(numsSize * 2);

    /*
     * A parallel array avoids the padding cost of a Hash_Entry structure and,
     * more importantly, the CPU cache penalty. The CPU doesn't read memory one
     * byte at a time; it fetches data in blocks called cache lines (typically
     * 64 bytes). While probing, the code only reads the "used" array, so 64
     * consecutive used flags fit neatly into a single 64-byte cache line.
     */
    int *table = malloc(sizeof(int) * cap);
    unsigned char *used = calloc(sizeof(int), cap);
    int mask = cap - 1;

    for (int i = 0; i < numsSize; i++) {
        int index = hash_key(nums[i], mask);

        while (used[index]) {
            if (table[index] == nums[i]) {
                free(table);
                free(used);
                return TRUE;
            }
            index = (index + 1) & mask;
        }

        used[index]  = TRUE;
        table[index] = nums[i];
    }

    free(table);
    free(used);
    return FALSE;
}
