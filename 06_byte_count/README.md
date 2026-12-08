# 06. Byte count framing

Concept: Count field specifies frame length including itself.

Logic: Length + 1, append data; receiver jumps by count. Two frames demonstrate boundaries.

Corrupted count can lose synchronization; flag-based framing can recover boundaries.

## Compile and execute

```text
gcc bytecount.c -o bytecount
./bytecount
```

## Practice example

```text
HELLO
WORLD
Count 6: HELLO
Count 6: WORLD
```

Sample output: bytecount.c

```text
Message 1: Message 2: Count 6: HELLO
Count 6: WORLD
```
