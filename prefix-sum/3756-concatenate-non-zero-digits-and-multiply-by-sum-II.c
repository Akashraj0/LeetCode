/*
 * 3756. Concatenate Non-Zero Digits and Multiply by Sum II | Medium | https://leetcode.com/problems/concatenate-non-zero-digits-and-multiply-by-sum-ii/
 * Approach: prefix arrays of the concatenated non-zero value, non-zero digit count and digit sum; each query is O(1)
 * Time: O(n + q) | Space: O(n)
 */

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

#define MOD 1000000007

/* Stores the prefix value of the concatenated non-zero digits and how many non-zero digits there are so far */
typedef struct {
    int ele;
    int pos;
} container;

int *sumAndMultiply(char *s, int **queries, int queriesSize,
                    int *queriesColSize, int *returnSize)
{
    int *result = malloc(sizeof(int) * queriesSize);
    int len = strlen(s);
    int prev_index = 0;

    *returnSize = 0;

    container *xprefix = malloc(sizeof(container) * len);
    int *sum = calloc(sizeof(int), len);

    long long *pow10 = malloc((len + 1) * sizeof(long long));

    pow10[0] = 1;
    for (int i = 1; i <= len; i++) {
        pow10[i] = (pow10[i - 1] * 10) % MOD;
    }

    xprefix[0].ele = s[0] - '0';
    if (xprefix[0].ele == 0) {
        xprefix[0].pos = 0;
    } else {
        xprefix[0].pos = 1;
    }

    sum[0] = s[0] - '0';

    for (int i = 1; i < len; i++) {
        if (s[i] - '0' != 0) {
            xprefix[i].ele = ((((long long)(xprefix[i - 1].ele % MOD) * 10) % MOD) + s[i] - '0');
            xprefix[i].pos = xprefix[i - 1].pos + 1;
            sum[i] = sum[i - 1] + (s[i] - '0');
        } else {
            xprefix[i] = xprefix[i - 1];
            sum[i] = sum[i - 1];
        }
    }

    *returnSize = queriesSize;

    for (int i = 0; i < queriesSize; i++) {
        int l = queries[i][0], r = queries[i][1];

        if (l == 0) {
            result[i] = ((long long)(xprefix[r].ele % MOD) * sum[r]) % MOD;
        } else {
            long long digit = (xprefix[r].pos - xprefix[l - 1].pos);
            long long sub = (xprefix[l - 1].ele * (pow10[digit] % MOD)) % MOD;
            long long ans = (((xprefix[r].ele - sub + MOD) % MOD) * (sum[r] - sum[l - 1])) % MOD;

            result[i] = ans;
        }
    }

    return result;
}

/* ------------------------------------------------------------------ */
/* Solution One: 2D range matrix (Time Limit Exceeded, kept for        */
/* reference). Renamed so it does not clash with the solution above.   */
/* ------------------------------------------------------------------ */

int *sumAndMultiply_matrix(char *s, int **queries, int queriesSize,
                           int *queriesColSize, int *returnSize)
{
    int len = strlen(s);
    int **sumPrefix = malloc(sizeof(int *) * len);
    int **xPrefix = malloc(sizeof(int *) * len);

    for (int i = 0; i < len; i++) {
        sumPrefix[i] = calloc(len, sizeof(int));
        xPrefix[i] = calloc(len, sizeof(int));
    }

    /* sumPrefix[i][j]: digit sum of the range [i, j] */
    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) {
            if (i == j) {
                sumPrefix[i][j] = s[j] - '0';
            } else {
                sumPrefix[i][j] = (s[j] - '0' + sumPrefix[i][j - 1]);
            }
        }
    }

    /* xPrefix[i][j]: concatenation of the non-zero digits of the range [i, j] */
    for (int i = 0; i < len; i++) {
        int digit = 1;

        for (int j = i; j < len; j++) {
            if (i == j) {
                if (s[j] - '0' != 0) {
                    xPrefix[i][j] = (s[j] - '0') * digit;
                    digit *= 10;
                }
            } else {
                if (s[j] - '0' == 0) {
                    xPrefix[i][j] = xPrefix[i][j - 1];
                } else {
                    int num = s[j] - '0';

                    xPrefix[i][j] = (long long)((long long)(xPrefix[i][j - 1] % 1000000007) * 10 + num) % 1000000007;
                }
            }
        }
    }

    int *result = malloc(sizeof(int) * queriesSize);

    *returnSize = queriesSize;

    for (int i = 0; i < queriesSize; i++) {
        int r = queries[i][0], c = queries[i][1];
        long long num = ((long long)sumPrefix[r][c] * xPrefix[r][c]) % 1000000007;

        result[i] = (int)num;
    }

    for (int i = 0; i < len; i++) {
        free(sumPrefix[i]);
        free(xPrefix[i]);
    }

    free(sumPrefix);
    free(xPrefix);

    return result;
}

/*
 * ====================================================================
 * Notes
 * ====================================================================
 *
 * Solution 1: 2D range matrix
 * --------------------------------------------------------------------
 * The first approach was to create a 2D matrix and store the possible
 * ranges for each index: each row corresponds to the left end of the range
 * and each column to the right end.
 *
 * Example: s = "0120"
 *
 *          0  1  2   3
 *       0  0  1  12  12
 *       1  0  1  12  12
 *       2  0  0  2   2
 *       3  0  0  0   0
 *
 * This approach cannot pass larger inputs: Time Limit Exceeded.
 *
 * Solution 2: Prefix array (idea taken from the comments)
 * --------------------------------------------------------------------
 * Create a prefix array holding two values for each element: the
 * concatenated value and the count of non-zero digits so far. Take every
 * new prefix element modulo 10^9 + 7 to keep it within range.
 *
 * The key to this approach is using the digit place to recover the actual
 * value of a range. To subtract the prefix before the left end
 * (prefix[l-1]), it must first be shifted up to the same digit place as the
 * right end, so that the difference leaves only the digits of the range.
 * The shift is 10^(number of non-zero digits in the range): multiply
 * prefix[l-1] by that and subtract it from prefix[r].
 *
 *     (prefix[r] - (prefix[l-1] * 10^(count[r] - count[l-1]))) % (10^9 + 7)
 *
 * where count[i] is the number of non-zero digits up to index i. Note it is
 * NOT 10^(r-l): zeros are skipped, so the shift counts only non-zero digits.
 *
 * Example: s = "0120"
 *
 *     index   0  1  2   3
 *     prefix  0  1  12  12
 *
 * Range [2, 3]:
 *
 *     count[3] - count[1] = 2 - 1 = 1 non-zero digit in the range
 *     (12) - ((1) * 10^1) = 2
 *
 * Things learned while doing this problem:
 *
 *   1. The digit place counts only non-zero elements, so it needs to be
 *      tracked with the non-zero count.
 *   2. Apply % MOD after every multiplication, otherwise the value can go
 *      beyond long long.
 *   3. Add MOD whenever a subtraction is done, to keep the sign positive.
 */
