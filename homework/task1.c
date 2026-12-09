#include <stdio.h>

int main(void)
{
    int num;
    int n;
    unsigned int rev = 0;
    char digits[32];
    int pos = 32;
    int i;

    printf("Enter a non-negative integer: ");

    if (scanf("%d", &num) != 1) {
        printf("Error: input is not an integer\n");
        return 1;
    }

    if (num < 0) {
        printf("Error: only non-negative numbers are supported\n");
        return 1;
    }

    n = num;
    if (n == 0) {
        pos--;
        digits[pos] = '0';
    }
    while (n > 0) {
        pos--;
        digits[pos] = (char)('0' + (n & 1));
        n >>= 1;
    }

    printf("Binary: ");
    for (i = pos; i < 32; i++) {
        printf("%c", digits[i]);
    }
    printf("\n");

    n = num;
    while (n > 0) {
        rev = (rev << 1) | (n & 1);
        n >>= 1;
    }

    if (rev == (unsigned int)num) {
        printf("%d is a binary palindrome\n", num);
    } else {
        printf("%d is not a binary palindrome\n", num);
    }

    return 0;
}
