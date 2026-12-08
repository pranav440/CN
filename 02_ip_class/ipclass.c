#include <stdio.h>

int main(void) {
    int a, b, c, d;
    char extra;

    printf("Enter IPv4: ");
    if (scanf("%3d.%3d.%3d.%3d%c", &a, &b, &c, &d, &extra) != 5 ||
        extra != '\n' ||
        a < 0 || a > 255 ||
        b < 0 || b > 255 ||
        c < 0 || c > 255 ||
        d < 0 || d > 255) {
        puts("Invalid IP");
        return 1;
    }

    if (a < 128) {
        puts("Class A");
    } else if (a < 192) {
        puts("Class B");
    } else if (a < 224) {
        puts("Class C");
    } else if (a < 240) {
        puts("Class D");
    } else {
        puts("Class E");
    }

    if (a == 0 && b == 0 && c == 0 && d == 0) {
        puts("Unspecified");
    } else if (a == 255 && b == 255 && c == 255 && d == 255) {
        puts("Limited broadcast");
    } else if (a == 127) {
        puts("Loopback");
    } else if (a == 0) {
        puts("Special-use 0/8");
    } else if (a == 10 || (a == 172 && b >= 16 && b <= 31) || (a == 192 && b == 168)) {
        puts("Private");
    } else if (a == 169 && b == 254) {
        puts("Link-local / APIPA");
    } else if (a >= 240) {
        puts("Reserved");
    } else if (a >= 224) {
        puts("Multicast");
    } else {
        puts("Other unicast (public candidate)");
    }

    return 0;
}
