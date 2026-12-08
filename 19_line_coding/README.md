# 19. Line coding (six techniques)

Concept: Digital data is represented by signal levels.

Logic: Use switch-case. Print first/second half of each bit as +1, 0, -1. For inversion methods remember previous level.

Manchester mandatory middle transition; differential Manchester 0 at start transition, 1 no start transition; AMI alternates marks.

Notes: Console signal-level representation, not a plotted waveform. Initial level +1; chosen NRZ-L and Manchester polarity convention stated in code. Official syllabus lab list includes line coding, though the example question bank does not.

## Compile and execute

```text
gcc linecoding.c -o linecoding
./linecoding
```

## Practice example

```text
101
5
1: (-1,+1)
0: (+1,-1)
1: (-1,+1)
```

Sample output: linecoding.c

```text
Bits: 1 Unipolar NRZ  2 Polar NRZ-L  3 NRZ-I
4 AMI  5 Manchester  6 Differential Manchester
1: (-1,+1)
0: (+1,-1)
1: (-1,+1)
```
