#include <stdio.h>

static unsigned read_u16(const unsigned char buf[], int offset) {
    return (unsigned) buf[offset] * 256u + (unsigned) buf[offset + 1];
}

static void print_mac(const unsigned char buf[], int offset) {
    for (int i = 0; i < 6; i++) {
        if (i > 0) {
            printf(":");
        }
        printf("%02X", buf[offset + i]);
    }
}

static void print_ip(const unsigned char buf[], int offset) {
    printf("%u.%u.%u.%u", buf[offset], buf[offset + 1], buf[offset + 2], buf[offset + 3]);
}

int main(void) {
    unsigned char frame[20000];
    unsigned val;
    int n = 0;
    int l3_offset = 14;

    puts("Paste Ethernet frame hex; finish with Ctrl+D:");
    while (n < (int) sizeof(frame) && scanf("%2x", &val) == 1) {
        frame[n++] = (unsigned char) val;
    }

    if (n < 14) {
        puts("Short Ethernet frame");
        return 1;
    }

    printf("Destination MAC: ");
    print_mac(frame, 0);
    printf("\n");

    printf("Source MAC: ");
    print_mac(frame, 6);
    printf("\n");

    unsigned ethertype = read_u16(frame, 12);
    if (ethertype == 0x8100 || ethertype == 0x88a8) {
        if (n < 18) {
            return 1;
        }
        ethertype = read_u16(frame, 16);
        l3_offset = 18;
    }

    printf("EtherType: 0x%04X\n", ethertype);
    if (ethertype != 0x0800) {
        puts("Not IPv4");
        return 0;
    }

    if (n < l3_offset + 20 || (frame[l3_offset] >> 4) != 4) {
        return 1;
    }

    int ihl = (frame[l3_offset] & 0x0f) * 4;
    int total_len = (int) read_u16(frame, l3_offset + 2);
    int proto = frame[l3_offset + 9];

    if (ihl < 20 || total_len < ihl || n < l3_offset + ihl) {
        return 1;
    }

    printf("IPv4 IHL=%d Total=%d TTL=%u Protocol=%d\n",
           ihl, total_len, frame[l3_offset + 8], proto);

    printf("Source IP: ");
    print_ip(frame, l3_offset + 12);
    printf("\n");

    printf("Destination IP: ");
    print_ip(frame, l3_offset + 16);
    printf("\n");

    if (read_u16(frame, l3_offset + 6) & 0x1fff) {
        puts("Non-first fragment");
        return 0;
    }

    int l4_offset = l3_offset + ihl;
    int end = l3_offset + total_len;
    if (end > n) {
        end = n;
    }

    if (proto == 6 && end >= l4_offset + 20) {
        int tcp_hdr = (frame[l4_offset + 12] >> 4) * 4;
        if (tcp_hdr < 20 || end < l4_offset + tcp_hdr) {
            return 1;
        }

        printf("TCP src=%u dst=%u header=%d flags=0x%02X\n",
               read_u16(frame, l4_offset),
               read_u16(frame, l4_offset + 2),
               tcp_hdr,
               frame[l4_offset + 13]);
    } else if (proto == 17 && end >= l4_offset + 8) {
        printf("UDP src=%u dst=%u length=%u checksum=0x%04X\n",
               read_u16(frame, l4_offset),
               read_u16(frame, l4_offset + 2),
               read_u16(frame, l4_offset + 4),
               read_u16(frame, l4_offset + 6));
    } else {
        puts("Other or truncated transport header");
    }

    return 0;
}
