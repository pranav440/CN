# 07. Flag byte with byte stuffing

Concept: Escape a flag or escape byte inside payload.

Logic: F = flag, E = ESC. Add E before every F/E. Receiver skips the added E, not the escaped data.

If ESC is data, add another ESC. Stuffing solves delimiter ambiguity, not data corruption.

Notes: F and E are illustrative single-byte delimiters, not literal protocol bytes.

## Compile and execute

```text
gcc bytestuff.c -o bytestuff
./bytestuff
```

## Practice example

```text
AFEB
Stuffed: FAEFEEBF
Recovered: AFEB
```

Sample output: bytestuff.c

```text
Data (F=flag, E=escape): Stuffed: FAEFEEBF
Recovered: AFEB
```
