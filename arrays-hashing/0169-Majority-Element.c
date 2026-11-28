/* ------------------------------------------------------------------ */
/* Solution One: Boyer-Moore Majority Vote                             */
/* ------------------------------------------------------------------ */

int majorityElement(int *nums, int numsSize)
{
    /*
     * Boyer-Moore Majority Vote Algorithm.
     * The majority element appears more than n/2 times, so it outnumbers
     * all the non-majority elements combined.
     *
     *   1. Walk along the array and count while the same breed keeps appearing.
     *   2. When a different breed appears, decrement the counter to cancel
     *      out the mismatch.
     *   3. When the counter hits zero, take the current element as the new
     *      breed and repeat.
     *   4. At the end, the breed left standing is the one that outlasted
     *      all the non-majority breeds.
     */
    int counter = 0, breed = -1;

    for (int i = 0; i < numsSize; i++) {
        /* Counter is zero: the breeds cancelled out, so start with the current one */
        if (counter == 0) {
            breed = nums[i];
        }

        /* Same breed: increment the counter, otherwise decrement it */
        nums[i] == breed ? counter++ : counter--;
    }

    return breed;
}

/* ------------------------------------------------------------------ */
/* Solution Two: Hash Table Counting (Open Addressing)                 */
/* ------------------------------------------------------------------ */

/* Stores information about a previously traversed element */
typedef struct {
    int count;
    int key;
    int used;
} Hash_Entry;

/* Returns the smallest power of two that is >= n */
int next_pow2(int n)
{
    int p = 1;

    while (p < n) {
        p = p << 1;
    }

    return p;
}

/* Hashing function (bit-mix hashing / Knuth style) */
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
    key = key & mask;

    return key;
}

int majorityElement_hash(int *nums, int numsSize)
{
    int table_size = next_pow2(numsSize);

    Hash_Entry *table = calloc(sizeof(Hash_Entry), table_size);

    int mask = table_size - 1;

    for (int i = 0; i < numsSize; i++) {
        int index = hash_key(nums[i], mask);

        /* Update the count if the key already exists */
        while (table[index].used) {
            if (table[index].key == nums[i]) {
                table[index].count++;
                break;
            }
            index = (index + 1) & mask;
        }

        /* If the key does not exist, insert the key and its count */
        if (!table[index].used) {
            table[index].used = 1;
            table[index].key  = nums[i];
            table[index].count++;
        }

        /* Search the table for the key and check whether its count is a majority */
        while (table[index].used) {
            if (table[index].key == nums[i]) {
                if (table[index].count > numsSize / 2) {
                    free(table);
                    return nums[i];
                }
            }
            index = (index + 1) & mask;
        }
    }

    free(table);
    return 0;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * Mistake made while analyzing the problem: starting the index traversal
 * from 1. This increases the branches in the code; start from index zero.
 */
