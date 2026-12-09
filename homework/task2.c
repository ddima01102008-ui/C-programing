#include <stdio.h>
#include <ctype.h>

int main(void)
{
    int count;
    int key;
    int i;
    char c;

    printf("Enter the number of characters to encrypt: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Invalid input: must be a positive integer\n");
        return 1;
    }

    printf("Enter encryption key [-128, 127]: ");
    if (scanf("%d", &key) != 1 || key < -128 || key > 127) {
        printf("Invalid input: key must be an integer in [-128, 127]\n");
        return 1;
    }

    i = 1;
    while (i <= count) {
        printf("Enter character %d: ", i);

        if (scanf(" %c", &c) != 1) {
            printf("Invalid input: no more characters\n");
            return 1;
        }

        if (!isalpha((unsigned char)c)) {
            printf("Invalid input: must be a valid alphabetic character\n");
            continue;
        }

        c = (char)tolower((unsigned char)c);

        c = (char)(((c - 'a' + key) % 26 + 26) % 26 + 'a');

        printf("Encrypted character: %c\n", c);
        i++;
    }

    return 0;
}
