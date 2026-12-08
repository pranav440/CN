# 10. Direct Sequence Spread Spectrum (DSSS)

Concept: Data is combined with a higher-rate chip sequence.

Logic: XOR every data bit with every chip -> recover using same sequence and majority vote.

DSSS uses chips; FHSS changes frequency. Chip rate is higher than data bit rate.

Notes: Ideal synchronized binary simulation, no physical modulation or channel noise.

## Compile and execute

```text
gcc dsss.c -o dsss
./dsss
```

## Practice example

```text
10 1011
Spread: 01001011
Recovered: 10
```

Sample output: dsss.c

```text
Data bits and chip sequence: Spread: 01001011
Recovered: 10
```
