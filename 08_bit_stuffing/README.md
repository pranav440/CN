# 08. Bit stuffing

Concept: Insert zero after five consecutive ones inside data.

Logic: Count consecutive ones -> append zero after fifth -> receiver skips inserted zero.

HDLC flag = 01111110. Do not stuff boundary flags.

## Compile and execute

```text
gcc bitstuff.c -o bitstuff
./bitstuff
```

## Practice example

```text
01111110
Frame: 01111110 011111010 01111110
Recovered: 01111110
```

Sample output: bitstuff.c

```text
Binary data: Frame: 01111110 011111010 01111110
Recovered: 01111110
```
