#include <stdio.h>

int main(void) {
    int n, hops;
    int freq[32];
    char bits[100];
    int slot = 0;

    printf("Number of frequencies: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 32) {
        return 1;
    }

    printf("Frequency values: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &freq[i]) != 1) {
            return 1;
        }
    }

    printf("Hop count per bit (positive): ");
    if (scanf("%d", &hops) != 1 || hops < 1 || hops > 20) {
        return 1;
    }

    printf("Bits: ");
    if (scanf("%99s", bits) != 1) {
        return 1;
    }

    for (int i = 0; bits[i] != '\0'; i++) {
        if (bits[i] != '0' && bits[i] != '1') {
            return 1;
        }

        for (int j = 0; j < hops; j++) {
            printf("Slot %d: bit %c on frequency %d\n", slot, bits[i], freq[slot % n]);
            slot++;
        }
    }

    return 0;
}
