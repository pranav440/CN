#include <stdio.h>

int main(void) {
    char data[100];
    char frame[202];
    int k = 0;

    printf("Data (F=flag, E=escape): ");
    if (scanf("%99s", data) != 1) {
        return 1;
    }

    frame[k++] = 'F';

    for (int i = 0; data[i] != '\0'; i++) {
        if (data[i] == 'F' || data[i] == 'E') {
            frame[k++] = 'E';
        }
        frame[k++] = data[i];
    }

    frame[k++] = 'F';
    frame[k] = '\0';

    printf("Stuffed: %s\n", frame);
    printf("Recovered: ");

    for (int i = 1; i < k - 1; i++) {
        if (frame[i] == 'E') {
            i++;
        }
        printf("%c", frame[i]);
    }
    printf("\n");

    return 0;
}
