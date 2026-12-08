# 11. Stop-and-Wait, ARQ and 1-bit sliding window

Concept: Stop-and-Wait sends one frame and waits. ARQ retries on timeout; alternating bit avoids duplicate delivery.

Logic: Mode 1 = no loss; mode 2/3 = frame/ACK loss once. Sequence alternates 0/1. Arrays show per-sequence sends, outstanding and acknowledgement.

ACK number is next expected sequence. Tt transmission delay; Tp propagation delay. No-loss round time Tt+2Tp.

Notes: Time starts at 0; RTO chosen as 2*(Tt+2Tp) from start of send. ACK transmission and processing negligible. Deterministic single-loss events, not real sockets.

## Compile and execute

```text
gcc stopwait.c -o stopwait
./stopwait
```

## Practice example

```text
3
3 1 2
0 1
Frame 1 ACK lost; duplicate discarded on retry.
Total sender time 25.00 ms; last receiver arrival 23.00 ms.
```

Sample output: stopwait.c

```text
Mode (1=Stop & Wait, 2=ARQ, 3=1-bit window): Frames, Tt, Tp (ms): Frame loss and ACK loss (0=none): RTO = 10.00 ms
t=0.00: Send frame 1 seq 0; timer expires 10.00
t=3.00: Receiver accepts frame 1
ACK lost; timeout
t=10.00: Send frame 1 seq 0; timer expires 20.00
Receiver discards duplicate
t=15.00: ACK 1 (next expected)
seq 0: Transmitted=2 Outstanding=0 Acknowledged=1
t=15.00: Send frame 2 seq 1; timer expires 25.00
t=18.00: Receiver accepts frame 2
t=20.00: ACK 0 (next expected)
seq 1: Transmitted=1 Outstanding=0 Acknowledged=1
t=20.00: Send frame 3 seq 0; timer expires 30.00
t=23.00: Receiver accepts frame 3
t=25.00: ACK 1 (next expected)
seq 0: Transmitted=3 Outstanding=0 Acknowledged=1
Total sender time 25.00 ms
Last receiver arrival 23.00 ms
```
