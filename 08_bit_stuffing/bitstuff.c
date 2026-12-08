#include <stdio.h>

int main(void) {
    char data[100];
    char out[130];
    int k = 0;
    int ones = 0;

    printf("Binary data: ");
    if (scanf("%99s", data) != 1) {
        return 1;
    }

    for (int i = 0; data[i] != '\0'; i++) {
        if (data[i] != '0' && data[i] != '1') {
            puts("Invalid binary input.");
            return 1;
        }

        out[k++] = data[i];

        if (data[i] == '1') {
            ones++;
        } else {
            ones = 0;
        }

        if (ones == 5) {
            out[k++] = '0';
            ones = 0;
        }
    }
    out[k] = '\0';

    printf("Frame: 01111110 %s 01111110\n", out);

    ones = 0;
    printf("Recovered: ");

    for (int i = 0; i < k; i++) {
        printf("%c", out[i]);

        if (out[i] == '1') {
            ones++;
        } else {
            ones = 0;
        }

        if (ones == 5) {
            i++;
            ones = 0;
        }
    }
    printf("\n");

    return 0;
}
