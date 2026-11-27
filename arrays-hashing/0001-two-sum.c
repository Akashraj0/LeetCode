/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

#define INDEX_ZERO 0
#define INDEX_ONE  1

/* ------------------------------------------------------------------ */
/* Solution Two: Sorting + Two Pointer                                 */
/* ------------------------------------------------------------------ */

/* Structure to store the array element and its original index */
typedef struct {
    int element;
    int position;
} STG;

/*
 * Comparator for qsort.
 * Uses (a > b) - (a < b) instead of (a - b) to avoid integer overflow.
 */
int difference(void const *a, void const *b)
{
    return (((STG *)a)->element > ((STG *)b)->element) -
           (((STG *)a)->element < ((STG *)b)->element);
}

int *twoSum2(int *nums, int numsSize, int target, int *returnSize)
{
    /* Copy the array elements into an array of structures */
    STG *cont = malloc(sizeof(STG) * numsSize);
    if (!cont) {
        *returnSize = 0;
        return NULL;
    }                                       /* O(n) space */

    /* Traverse the array and copy it to the container */
    for (int i = 0; i < numsSize; i++) {
        cont[i].element  = nums[i];
        cont[i].position = i;
    }                                       /* O(n) time */

    /* Sort the container array */
    qsort(cont, numsSize, sizeof(cont[0]), difference);   /* O(n log n) */

    /* Allocate memory to store and return the indexes */
    int *result = calloc(sizeof(int), 2);
    if (!result) {
        free(cont);
        *returnSize = 0;
        return NULL;
    }                                       /* O(1) space */
    *returnSize = 2;

    /*
     * Find the pair.
     * Logic: a + b == target
     *   Case 1: a + b < target -> a needs a bigger number (b is already the largest).
     *   Case 2: a + b > target -> b needs a smaller number (a is already the smallest).
     */
    int left = 0, right = numsSize - 1;

    while (left < right) {
        int sum = cont[left].element + cont[right].element;

        if (sum == target) {
            result[INDEX_ZERO] = cont[left].position;
            result[INDEX_ONE]  = cont[right].position;
            break;
        } else if (sum < target) {
            left++;
        } else {
            right--;
        }
    }                                       /* O(n) time */

    /* Free the heap memory */
    free(cont);
    return result;
}

/* ------------------------------------------------------------------ */
/* Solution One: Complement Lookup using Open Addressing Hash Table    */
/* ------------------------------------------------------------------ */

/* Stores information about a previously traversed element */
typedef struct {
    int key;
    int pos;
    int used;
} Hash_Entry;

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

int *twoSum(int *nums, int numsSize, int target, int *returnSize)
{
    *returnSize = 0;

    /* Create the hash table */
    int table_size = next_power2(numsSize);

    Hash_Entry *table = calloc(sizeof(Hash_Entry), table_size);
    if (!table) {
        return NULL;
    }                                       /* O(n) space */

    /* Allocate memory to store and return the indexes */
    int *result = calloc(sizeof(int), 2);
    if (!result) {
        free(table);
        return NULL;
    }                                       /* O(1) space */
    *returnSize = 2;

    int mask = table_size - 1;

    for (int i = 0; i < numsSize; i++) {
        int com   = target - nums[i];
        int index = hash_key(com, mask);

        /* Search for the complement in the table (linear probing).
           If found, return the indexes. */
        while (table[index].used) {
            if (table[index].key == com) {
                result[INDEX_ZERO] = i;
                result[INDEX_ONE]  = table[index].pos;
                free(table);
                return result;
            }
            index = (index + 1) & mask;
        }                                   /* O(1) time, best case */

        /* Insert the current element into the table */
        index = hash_key(nums[i], mask);

        while (table[index].used) {
            if (table[index].key == nums[i]) {
                break;
            }
            index = (index + 1) & mask;
        }                                   /* O(1) time, best case */

        if (!table[index].used) {
            table[index].used = 1;
            table[index].pos  = i;
            table[index].key  = nums[i];
        }
    }                                       /* O(n) time */

    free(table);
    return result;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * The problem states that exactly one pair in the array sums to target.
 *
 * Constraints:
 *   1. The array is not sorted, so a two-ended traversal is not possible directly.
 *   2. Sorting makes the two-pointer traversal possible, but the original
 *      element positions are lost (hence the STG struct).
 *   3. Numbers range from -10^9 to 10^9.
 *
 * --------------------------------------------------------------------
 * Solution One: Hash map (linear probing)
 * --------------------------------------------------------------------
 *   Time  : O(n)
 *   Space : O(n * 2)
 *
 *   Not ideal in every case because of the uncertainty in memory usage.
 *   A typical system's available heap is limited, and on embedded systems
 *   memory management is crucial; this could lead to functional or software
 *   failure. Not advised there, but fine for systems where memory is not
 *   a concern.
 *
 *   It took some time to understand the concepts and optimizations in it:
 *     - Open hashing
 *     - Knuth hashing key
 *     - Bitwise operations used to build the key, and why this sequence is followed
 *
 * --------------------------------------------------------------------
 * Solution Two: Sort + Two Pointer
 * --------------------------------------------------------------------
 *   Time  : O(n log n)
 *   Space : O(n)
 *
 *   This approach comes easily to mind because it avoids writing a hash table.
 *
 * --------------------------------------------------------------------
 * Comparison
 * --------------------------------------------------------------------
 *   Space:  Solution One O(n * 2)    | Solution Two O(n)
 *   Time:   Solution One O(n)        | Solution Two O(n log n)
 *
 *   The fastest solution is not necessarily the most suitable one for an
 *   embedded system with memory constraints, e.g. a system with 256 MB.
 *
 *   Hash entry size:
 *
 *       typedef struct {
 *           int  key;
 *           int  pos;
 *           bool used;
 *       } Hash_Entry;
 *
 *   On a 32-bit system: 4 + 4 + 1 + 3 (padding) = 12 bytes.
 *   For 40,000 entries: 40,000 * 12 = 480,000 bytes = 480 KB. This is costly.
 *
 *   => Sorting + Two Pointer is the better approach for embedded systems.
 */
