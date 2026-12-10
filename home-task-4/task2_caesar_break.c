/*
 * Home Task 4, Task 2: break a Caesar cipher by frequency analysis.
 *
 * Encryption (as in Home Task 3): every letter is shifted FORWARD by key
 * positions in the alphabet. Here letters A-Z and a-z keep their case and
 * all other characters stay unchanged. Decryption shifts back by key.
 *
 * Why frequency counting works: in English text the letters are far from
 * uniform. 'e' makes up about 13% of letters, 't' about 9%, 'a' about 8%,
 * while the average is only 100/26 ~ 4%. A Caesar shift moves this whole
 * frequency profile by key positions, so the key is the shift that best
 * lines the observed profile up with the standard English one.
 *
 * Instead of only matching "most frequent letter = e" we compare the whole
 * profile with the chi-squared statistic for every one of the 26 keys and
 * take the smallest. This is more reliable, also on short strings.
 *
 * Build: gcc -std=c11 -Wall -Wextra -o task2_caesar_break task2_caesar_break.c
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 4096
#define ALPHABET 26

/* Standard English letter frequencies in percent, index 0 = 'a'. */
static const double ENGLISH_FREQ[ALPHABET] = {
    8.2,  /* a */ 1.5,  /* b */ 2.8,  /* c */ 4.3,  /* d */ 12.7, /* e */
    2.2,  /* f */ 2.0,  /* g */ 6.1,  /* h */ 7.0,  /* i */ 0.15, /* j */
    0.8,  /* k */ 4.0,  /* l */ 2.4,  /* m */ 6.7,  /* n */ 7.5,  /* o */
    1.9,  /* p */ 0.10, /* q */ 6.0,  /* r */ 6.3,  /* s */ 9.1,  /* t */
    2.8,  /* u */ 1.0,  /* v */ 2.4,  /* w */ 0.15, /* x */ 2.0,  /* y */
    0.07  /* z */
};

/* Count letters case-insensitively; return the total number of letters. */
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

/*
 * Chi-squared between the text decrypted with `key` and English.
 * A ciphertext letter with index i decrypts to plaintext index (i - key),
 * so the plaintext letter p was observed counts[(p + key) % 26] times.
 */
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

/* Try all 26 keys and return the one with the smallest chi-squared. */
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

/* Shift every letter back by key in place; keep case and non-letters. */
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
