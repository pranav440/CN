# 09. Frequency Hopping Spread Spectrum (FHSS)

Concept: Carrier frequency changes according to a shared hopping pattern.

Logic: Read frequencies and bits; use t modulo number of frequencies to repeat hop pattern.

FHSS uses frequency hopping; receiver must synchronize hopping. Fast hopping: multiple hops per symbol.

Notes: Illustrative repeating sequence, not a radio transmitter or cryptographic hopping sequence.

## Compile and execute

```text
gcc fhss.c -o fhss
./fhss
```

## Practice example

```text
3
100 200 300
1
1011
Frequency sequence: 100,200,300,100
```

Sample output: fhss.c

```text
Number of frequencies: Frequency values: Hop count per bit (positive): Bits: Slot 0: bit 1 on frequency 100
Slot 1: bit 0 on frequency 200
Slot 2: bit 1 on frequency 300
Slot 3: bit 1 on frequency 100
```
