#include <stdio.h>

int main(void) {
    int n, mode, lost, lost_ack;
    double tt, tp, rto;
    double t = 0.0;
    double receiver = 0.0;
    int transmitted[2] = {0};
    int outstanding[2] = {0};
    int ack[2] = {0};

    printf("Mode (1=Stop & Wait, 2=ARQ, 3=1-bit window): ");
    if (scanf("%d", &mode) != 1 || mode < 1 || mode > 3) {
        return 1;
    }

    printf("Frames, Tt, Tp (ms): ");
    if (scanf("%d %lf %lf", &n, &tt, &tp) != 3 || n < 1 || n > 1000 || tt <= 0 || tp < 0) {
        return 1;
    }

    lost = 0;
    lost_ack = 0;

    if (mode != 1) {
        printf("Frame loss and ACK loss (0=none): ");
        if (scanf("%d %d", &lost, &lost_ack) != 2 ||
            lost < 0 || lost > n || lost_ack < 0 || lost_ack > n) {
            return 1;
        }
    }

    rto = 2.0 * (tt + 2.0 * tp);
    printf("RTO = %.2f ms\n", rto);

    int seq = 0;
    int expected = 0;

    for (int f = 1; f <= n; f++) {
        ack[seq] = 0;
        outstanding[seq] = 1;

        while (outstanding[seq]) {
            transmitted[seq]++;
            printf("t=%.2f: Send frame %d seq %d; timer expires %.2f\n", t, f, seq, t + rto);

            if (f == lost) {
                lost = 0;
                puts("Frame lost; timeout");
                t += rto;
                continue;
            }

            receiver = t + tt + tp;

            if (seq == expected) {
                printf("t=%.2f: Receiver accepts frame %d\n", receiver, f);
                expected = 1 - expected;
            } else {
                puts("Receiver discards duplicate");
            }

            if (f == lost_ack) {
                lost_ack = 0;
                puts("ACK lost; timeout");
                t += rto;
                continue;
            }

            t += tt + 2.0 * tp;
            ack[seq] = 1;
            outstanding[seq] = 0;

            printf("t=%.2f: ACK %d (next expected)\n", t, expected);
            printf("seq %d: Transmitted=%d Outstanding=%d Acknowledged=%d\n",
                   seq, transmitted[seq], outstanding[seq], ack[seq]);
        }

        seq = 1 - seq;
    }

    printf("Total sender time %.2f ms\n", t);
    printf("Last receiver arrival %.2f ms\n", receiver);

    return 0;
}
