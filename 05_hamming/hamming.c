#include <stdio.h>
#include <string.h>

int main(void) {
    char msg[32];
    int code[22] = {0};
    int k = 0;
    int pos;
    int syndrome = 0;

    printf("Two ASCII characters: ");
    if (scanf("%31s", msg) != 1 || strlen(msg) != 2 ||
        (unsigned char) msg[0] > 127 || (unsigned char) msg[1] > 127) {
        puts("Please enter exactly two ASCII characters.");
        return 1;
    }

    /* Place 16 data bits while leaving powers of two (1, 2, 4, 8, 16) for parity */
    for (int i = 1; i <= 21; i++) {
        if ((i & (i - 1)) != 0) {
            code[i] = (msg[k / 8] >> (7 - (k % 8))) & 1;
            k++;
        }
    }

    for (int p = 1; p <= 16; p *= 2) {
        for (int i = 1; i <= 21; i++) {
            if ((i & p) && i != p) {
                code[p] ^= code[i];
            }
        }
    }

    printf("Codeword: ");
    for (int i = 1; i <= 21; i++) {
        printf("%d", code[i]);
    }
    printf("\n");

    printf("Flip position (0-21): ");
    if (scanf("%d", &pos) != 1 || pos < 0 || pos > 21) {
        puts("Invalid position.");
        return 1;
    }

    if (pos > 0) {
        code[pos] ^= 1;
    }

    for (int p = 1; p <= 16; p *= 2) {
        int check = 0;
        for (int i = 1; i <= 21; i++) {
            if (i & p) {
                check ^= code[i];
            }
        }
        if (check) {
            syndrome += p;
        }
    }

    if (syndrome == 0) {
        puts("No error detected");
    } else if (syndrome <= 21) {
        printf("Error at %d; correcting\n", syndrome);
        code[syndrome] ^= 1;
    } else {
        puts("Cannot correct");
        return 1;
    }

    printf("Corrected data: ");
    int val = 0;
    k = 0;
    for (int i = 1; i <= 21; i++) {
        if ((i & (i - 1)) != 0) {
            val = (val * 2) + code[i];
            k++;
            if (k % 8 == 0) {
                printf("%c", val);
                val = 0;
            }
        }
    }
    printf("\n");

    return 0;
}
