#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 4096
#define ALPHABET 26

static const double ENGLISH_FREQ[ALPHABET] = {
    8.2, 1.5, 2.8, 4.3, 12.7,
    2.2, 2.0, 6.1, 7.0, 0.15,
    0.8, 4.0, 2.4, 6.7, 7.5,
    1.9, 0.10, 6.0, 6.3, 9.1,
    2.8, 1.0, 2.4, 0.15, 2.0,
    0.07
};

static int count_letters(const char *text, int counts[ALPHABET])
{
    int total = 0;
    size_t i;

    for (i = 0; i < ALPHABET; i++) {
        counts[i] = 0;
    }
    for (i = 0; text[i] != '\0'; i++) {
        unsigned char c = (unsigned char)text[i];
        if (isalpha(c)) {
            counts[tolower(c) - 'a']++;
            total++;
        }
    }
    return total;
}

static double chi_squared(const int counts[ALPHABET], int total, int key)
{
    double chi = 0.0;
    int p;

    for (p = 0; p < ALPHABET; p++) {
        double observed = counts[(p + key) % ALPHABET];
        double expected = total * ENGLISH_FREQ[p] / 100.0;
        double diff = observed - expected;
        chi += diff * diff / expected;
    }
    return chi;
}

static int find_key(const int counts[ALPHABET], int total)
{
    int best_key = 0;
    double best_chi = chi_squared(counts, total, 0);
    int key;

    for (key = 1; key < ALPHABET; key++) {
        double chi = chi_squared(counts, total, key);
        if (chi < best_chi) {
            best_chi = chi;
            best_key = key;
        }
    }
    return best_key;
}

static void decrypt(char *text, int key)
{
    size_t i;

    for (i = 0; text[i] != '\0'; i++) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            text[i] = (char)('a' + (c - 'a' - key + ALPHABET) % ALPHABET);
        } else if (c >= 'A' && c <= 'Z') {
            text[i] = (char)('A' + (c - 'A' - key + ALPHABET) % ALPHABET);
        }
    }
}

int main(void)
{
    char text[BUF_SIZE];
    int counts[ALPHABET];
    int total;
    int key;

    printf("Enter encrypted text: ");
    if (fgets(text, sizeof text, stdin) == NULL) {
        printf("Error: no input\n");
        return 1;
    }
    text[strcspn(text, "\n")] = '\0';

    total = count_letters(text, counts);
    if (total == 0) {
        printf("Error: the text contains no letters, the key cannot be found\n");
        return 1;
    }

    key = find_key(counts, total);
    decrypt(text, key);

    printf("Encryption key: %d\n", key);
    printf("Decrypted text: %s\n", text);

    printf("\nComplexity analysis:\n");
    printf("  Time:  O(n), n = length of the text. Counting letters is O(n),\n");
    printf("         trying 26 keys x 26 letters is a constant O(1),\n");
    printf("         decryption is O(n).\n");
    printf("  Space: O(1) extra memory - only fixed arrays of 26 elements\n");
    printf("         (the fixed input buffer is not part of the algorithm).\n");

    return 0;
}

/*
 * Complexity analysis
 * -------------------
 * Time:  O(n), where n is the length of the input string.
 *        - counting letter frequencies: one pass, O(n);
 *        - trying 26 keys, each compared over 26 letters: 26 x 26 steps,
 *          a constant, O(1);
 *        - decryption: one pass, O(n).
 * Space: O(1) extra memory. Only fixed-size arrays of 26 elements (the
 *        counts and the frequency table) and a few scalars are used.
 *        The fixed input buffer holds the input and is not part of the
 *        algorithm.
 */
