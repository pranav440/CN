# 04. CRC on 16-bit ASCII data

Concept: CRC detects corruption using modulo-2 XOR division. It does not generally correct the corrupted bit.

Logic: Two ASCII bytes -> 16 bits -> append 4 zeros -> XOR by 10011 -> append remainder -> flip optional bit -> divide again. Retransmit retained original if error detected.

XOR: same bits 0, different 1. Generator length 5 -> CRC length 4. Zero remainder means no error detected, not guaranteed error-free.

Notes: Selected generator 10011 because Q3 gives none. ARQ is simulated locally; no real network retransmission.

## Compile and execute

```text
gcc crc.c -o crc
./crc
```

## Practice example

```text
AB
0   (no corruption)
AB
5   (run again, single-bit corruption)
```

Sample output: crc.c

```text
Two ASCII characters: CRC: 0110
Codeword: 01000001010000100110
Flip position (0-20): Error detected. NAK: retransmit original codeword.
Retransmission accepted (simulated).
```
