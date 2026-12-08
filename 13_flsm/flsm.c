#include <stdio.h>
#include <stdint.h>

void print_ip(uint32_t addr) {
    printf("%u.%u.%u.%u",
           (unsigned) (addr >> 24),
           (unsigned) ((addr >> 16) & 255),
           (unsigned) ((addr >> 8) & 255),
           (unsigned) (addr & 255));
}

int main(void) {
    unsigned a, b, c, d;
    int prefix, n;
    int bits = 0;

    printf("IPv4 and original prefix: ");
    if (scanf("%u.%u.%u.%u %d", &a, &b, &c, &d, &prefix) != 5 ||
        a > 255 || b > 255 || c > 255 || d > 255 || prefix < 0 || prefix > 30) {
        return 1;
    }

    printf("Number of equal subnets: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 1024) {
        return 1;
    }

    while ((1u << bits) < (unsigned) n) {
        bits++;
    }

    int new_prefix = prefix + bits;
    if (new_prefix > 30) {
        puts("Not enough usable host bits");
        return 1;
    }

    uint32_t base = (a << 24) | (b << 16) | (c << 8) | d;
    uint32_t old_mask = 0;
    if (prefix > 0) {
        old_mask = UINT32_MAX << (32 - prefix);
    }
    base &= old_mask;

    uint64_t block = 1ULL << (32 - new_prefix);
    uint32_t mask = 0;
    if (new_prefix > 0) {
        mask = UINT32_MAX << (32 - new_prefix);
    }

    printf("New prefix /%d; mask ", new_prefix);
    print_ip(mask);
    printf("\n");

    for (int i = 0; i < n; i++) {
        uint32_t lo = (uint32_t) (base + i * block);
        uint32_t hi = (uint32_t) (lo + block - 1);

        printf("Subnet %d: ", i + 1);
        print_ip(lo);
        printf(" - ");
        print_ip(hi);
        printf(" | usable ");
        print_ip(lo + 1);
        printf(" - ");
        print_ip(hi - 1);
        printf("\n");
    }

    return 0;
}
