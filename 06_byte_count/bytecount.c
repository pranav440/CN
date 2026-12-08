#include <stdio.h>
#include <string.h>

int main(void) {
    unsigned char frame[200];
    char data[100];
    int total = 0;
    int len;

    for (int i = 0; i < 2; i++) {
        printf("Message %d: ", i + 1);
        if (scanf("%99s", data) != 1) {
            return 1;
        }

        len = (int) strlen(data);
        frame[total++] = (unsigned char) (len + 1);

        for (int j = 0; j < len; j++) {
            frame[total++] = (unsigned char) data[j];
        }
    }

    for (int i = 0; i < total; i += len) {
        len = frame[i];
        printf("Count %d: ", len);

        for (int j = 1; j < len; j++) {
            printf("%c", frame[i + j]);
        }
        printf("\n");
    }

    return 0;
}
