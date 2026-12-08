#include <stdio.h>
#include <string.h>

int main(void) {
    char data[100];
    char chip[50];
    char out[5000];
    int k = 0;

    printf("Data bits and chip sequence: ");
    if (scanf("%99s %49s", data, chip) != 2) {
        return 1;
    }

    int chip_len = (int) strlen(chip);
    for (int j = 0; j < chip_len; j++) {
        if (chip[j] != '0' && chip[j] != '1') {
            return 1;
        }
    }

    for (int i = 0; data[i] != '\0'; i++) {
        if (data[i] != '0' && data[i] != '1') {
            return 1;
        }

        for (int j = 0; j < chip_len; j++) {
            int bit = (data[i] - '0') ^ (chip[j] - '0');
            out[k++] = (char) (bit + '0');
        }
    }
    out[k] = '\0';

    printf("Spread: %s\n", out);
    printf("Recovered: ");

    for (int i = 0; i < k; i += chip_len) {
        int ones = 0;

        for (int j = 0; j < chip_len; j++) {
            ones += (out[i + j] - '0') ^ (chip[j] - '0');
        }

        if (ones * 2 > chip_len) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");

    return 0;
}
