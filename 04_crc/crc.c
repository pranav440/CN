#include <stdio.h>
#include <string.h>

void divide(int data[]) {
    int gen[5] = {1, 0, 0, 1, 1};

    for (int i = 0; i < 16; i++) {
        if (data[i] == 1) {
            for (int j = 0; j < 5; j++) {
                data[i + j] ^= gen[j];
            }
        }
    }
}

int main(void) {
    char msg[32];
    int bits[20] = {0};
    int temp[20];
    int pos;
    int error = 0;

    printf("Two ASCII characters: ");
    if (scanf("%31s", msg) != 1 || strlen(msg) != 2 ||
        (unsigned char) msg[0] > 127 || (unsigned char) msg[1] > 127) {
        puts("Please enter exactly two ASCII characters.");
        return 1;
    }

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 8; j++) {
            bits[i * 8 + j] = (msg[i] >> (7 - j)) & 1;
        }
    }

    memcpy(temp, bits, sizeof(bits));
    divide(temp);

    printf("CRC: ");
    for (int i = 16; i < 20; i++) {
        bits[i] = temp[i];
        printf("%d", bits[i]);
    }
    printf("\n");

    printf("Codeword: ");
    for (int i = 0; i < 20; i++) {
        printf("%d", bits[i]);
    }
    printf("\n");

    printf("Flip position (0-20): ");
    if (scanf("%d", &pos) != 1 || pos < 0 || pos > 20) {
        puts("Invalid position.");
        return 1;
    }

    memcpy(temp, bits, sizeof(bits));
    if (pos > 0) {
        temp[pos - 1] ^= 1;
    }

    divide(temp);

    for (int i = 16; i < 20; i++) {
        if (temp[i] != 0) {
            error = 1;
            break;
        }
    }

    if (error) {
        puts("Error detected. NAK: retransmit original codeword.");

        memcpy(temp, bits, sizeof(bits));
        divide(temp);

        error = 0;
        for (int i = 16; i < 20; i++) {
            if (temp[i] != 0) {
                error = 1;
                break;
            }
        }

        if (!error) {
            puts("Retransmission accepted (simulated).");
        }
    } else {
        puts("No error detected.");
    }

    return 0;
}
