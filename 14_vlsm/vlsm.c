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
    int hosts[100];
    int dept_id[100];

    printf("IPv4 and original prefix: ");
    if (scanf("%u.%u.%u.%u %d", &a, &b, &c, &d, &prefix) != 5 ||
        a > 255 || b > 255 || c > 255 || d > 255 || prefix < 0 || prefix > 30) {
        return 1;
    }

    printf("Departments: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 1;
    }

    printf("Host requirements: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &hosts[i]) != 1 || hosts[i] < 1) {
            return 1;
        }
        dept_id[i] = i + 1;
    }

    /* Sort descending so largest blocks are placed first */
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (hosts[i] < hosts[j]) {
                int tmp = hosts[i];
                hosts[i] = hosts[j];
                hosts[j] = tmp;

                tmp = dept_id[i];
                dept_id[i] = dept_id[j];
                dept_id[j] = tmp;
            }
        }
    }

    uint32_t mask = 0;
    if (prefix > 0) {
        mask = UINT32_MAX << (32 - prefix);
    }

    uint64_t cur = ((a << 24) | (b << 16) | (c << 8) | d) & mask;
    uint64_t end = cur + (1ULL << (32 - prefix));

    for (int i = 0; i < n; i++) {
        int host_bits = 2;
        while ((1ULL << host_bits) < (uint64_t) hosts[i] + 2) {
            host_bits++;
        }

        uint64_t block_size = 1ULL << host_bits;
        if (cur + block_size > end) {
            puts("Insufficient addresses");
            return 1;
        }

        uint32_t sub_mask = 0;
        if (host_bits < 32) {
            sub_mask = UINT32_MAX << host_bits;
        }

        printf("Dept %d (%d hosts): ", dept_id[i], hosts[i]);
        print_ip((uint32_t) cur);
        printf("/%d mask ", 32 - host_bits);
        print_ip(sub_mask);
        printf(" broadcast ");
        print_ip((uint32_t) (cur + block_size - 1));
        printf("\n");

        cur += block_size;
    }

    return 0;
}
