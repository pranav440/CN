# 12. Go-Back-N and Selective Repeat with timings

Concept: GBN discards out-of-order frames and resends from loss; SR buffers correct out-of-order frames and resends only lost frame.

Logic: Send each fixed-size window in order. Show transmission timestamps, timers, ACK arrival and retries.

GBN maximum W=2^m-1, receiver W=1. SR equal windows max 2^(m-1).

Notes: A batch-window timing model, not fully pipelined sliding-window event simulation. ACK labels refer to received frames; ideal fixed delays and one loss; RTO = 2*(W*Tt+2Tp). GBN real implementations generally use one oldest-unacknowledged timer; displayed expiry is illustrative. Receiver time is last arrival, not CPU processing time.

## Compile and execute

```text
gcc window.c -o window
./window
```

## Practice example

```text
1 6 3 2
1 2
Window 1-3: retry 2-3.
Mode 2 with same inputs: retry 2 only.
```

Sample output: window.c

```text
Mode (1=GBN, 2=SR), frames, window, lost (0=none): Tt and Tp (ms): RTO 14.00 ms

Window 1-3, starts 0.00
t=0.00: Send 1; timer expires 14.00
t=3.00: Receiver accepts/buffers 1; ACK at 5.00
t=1.00: Send 2; timer expires 15.00
Lost
t=2.00: Send 3; timer expires 16.00
t=5.00: Receiver accepts/buffers 3; ACK at 7.00
t=15.00: Timeout, retransmit 2-2
t=18.00: Receive retry 2; ACK at 20.00
Sender window time 20.00 ms; receiver last-arrival offset 18.00 ms

Window 4-6, starts 20.00
t=20.00: Send 4; timer expires 34.00
t=23.00: Receiver accepts/buffers 4; ACK at 25.00
t=21.00: Send 5; timer expires 35.00
t=24.00: Receiver accepts/buffers 5; ACK at 26.00
t=22.00: Send 6; timer expires 36.00
t=25.00: Receiver accepts/buffers 6; ACK at 27.00
Sender window time 7.00 ms; receiver last-arrival offset 5.00 ms
Total sender time 27.00 ms; last receiver arrival 25.00 ms
```
