#include <stdio.h>

int main(void) {
    int mode, n, w, lost;
    double tt, tp, rto;
    double t = 0.0;
    double rx = 0.0;

    printf("Mode (1=GBN, 2=SR), frames, window, lost (0=none): ");
    if (scanf("%d %d %d %d", &mode, &n, &w, &lost) != 4 ||
        mode < 1 || mode > 2 || n < 1 || n > 1000 || w < 1 || w > n || lost < 0 || lost > n) {
        return 1;
    }

    printf("Tt and Tp (ms): ");
    if (scanf("%lf %lf", &tt, &tp) != 2 || tt <= 0 || tp < 0) {
        return 1;
    }

    rto = 2.0 * (w * tt + 2.0 * tp);
    printf("RTO %.2f ms\n", rto);

    for (int base = 1; base <= n; base += w) {
        int end = base + w - 1;
        if (end > n) {
            end = n;
        }

        double start = t;
        double round_rx = 0.0;

        printf("\nWindow %d-%d, starts %.2f\n", base, end, start);

        for (int i = base; i <= end; i++) {
            double send_time = start + (i - base) * tt;
            printf("t=%.2f: Send %d; timer expires %.2f\n", send_time, i, send_time + rto);

            if (i == lost) {
                puts("Lost");
                continue;
            }

            rx = send_time + tt + tp;
            round_rx = rx;

            if (mode == 1 && lost >= base && i > lost) {
                puts("Receiver discards out-of-order frame");
            } else {
                printf("t=%.2f: Receiver accepts/buffers %d; ACK at %.2f\n", rx, i, rx + tp);
            }
        }

        t = start + (end - base + 1) * tt + 2.0 * tp;

        if (lost >= base && lost <= end) {
            double retry = start + (lost - base) * tt + rto;
            int last = lost;

            if (mode == 1) {
                last = end;
            }

            printf("t=%.2f: Timeout, retransmit %d-%d\n", retry, lost, last);

            for (int i = lost; i <= last; i++) {
                rx = retry + (i - lost + 1) * tt + tp;
                round_rx = rx;
                printf("t=%.2f: Receive retry %d; ACK at %.2f\n", rx, i, rx + tp);
            }

            t = retry + (last - lost + 1) * tt + 2.0 * tp;
        }

        printf("Sender window time %.2f ms; receiver last-arrival offset %.2f ms\n",
               t - start, round_rx - start);
    }

    printf("Total sender time %.2f ms; last receiver arrival %.2f ms\n", t, rx);

    return 0;
}
