#include <stdio.h>

int main(void) {
    char bits[100];
    int choice;
    int prev = 1;
    int last_mark = -1;

    printf("Bits: ");
    if (scanf("%99s", bits) != 1) {
        return 1;
    }

    puts("1 Unipolar NRZ  2 Polar NRZ-L  3 NRZ-I");
    puts("4 AMI  5 Manchester  6 Differential Manchester");

    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 6) {
        return 1;
    }

    for (int i = 0; bits[i] != '\0'; i++) {
        int b = bits[i] - '0';
        int first = 0;
        int second = 0;

        if (b != 0 && b != 1) {
            return 1;
        }

        switch (choice) {
            case 1:
                first = b;
                second = b;
                break;

            case 2:
                first = b ? 1 : -1;
                second = first;
                break;

            case 3:
                if (b == 1) {
                    prev = -prev;
                }
                first = prev;
                second = first;
                break;

            case 4:
                if (b == 1) {
                    last_mark = -last_mark;
                    first = last_mark;
                }
                second = first;
                break;

            case 5:
                first = b ? -1 : 1;
                second = -first;
                break;

            case 6:
                if (b == 0) {
                    prev = -prev;
                }
                first = prev;
                second = -first;
                prev = second;
                break;
        }

        printf("%d: (%+d,%+d)\n", b, first, second);
    }

    return 0;
}
