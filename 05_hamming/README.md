# 05. Hamming code on 16-bit ASCII data

Concept: Hamming code uses even parity checks to locate and correct a single-bit error. 2^5 >= 16+5+1.

Logic: Reserve powers of 2 -> insert 16 bits -> XOR parity groups -> flip bit -> compute syndrome -> flip syndrome position.

Parity at 1,2,4,8,16. Syndrome = sum of failing parity positions. Hamming(21,16) is shortened Hamming.

Notes: Assumes at most one bit error; no SECDED extra parity. Standard Hamming correction cannot reliably distinguish all double errors.

## Compile and execute

```text
gcc hamming.c -o hamming
./hamming
```

## Practice example

```text
AB
5
Error at 5; correcting
Corrected data: AB
```

Sample output: hamming.c

```text
Two ASCII characters: Codeword: 110010000001010100010
Flip position (0-21): Error at 5; correcting
Corrected data: AB
```
