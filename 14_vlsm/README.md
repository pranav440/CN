# 14. Variable Length Subnetting (VLSM)

Concept: Allocate different block sizes according to required hosts.

Logic: Sort hosts descending -> smallest power of two >= hosts+2 -> assign aligned blocks sequentially.

VLSM saves addresses. Largest first avoids alignment gaps; /25 provides 126 usable hosts.

Notes: Ordinary network/broadcast subnet rules; not /31 links. Stops if parent network capacity is insufficient.

## Compile and execute

```text
gcc vlsm.c -o vlsm
./vlsm
```

## Practice example

```text
192.168.1.0 24
3
100 50 20
Dept 1: .0/25; Dept 2: .128/26; Dept 3: .192/27
```

Sample output: vlsm.c

```text
IPv4 and original prefix: Departments: Host requirements: Dept 1 (100 hosts): 192.168.1.0/25 mask 255.255.255.128 broadcast 192.168.1.127
Dept 2 (50 hosts): 192.168.1.128/26 mask 255.255.255.192 broadcast 192.168.1.191
Dept 3 (20 hosts): 192.168.1.192/27 mask 255.255.255.224 broadcast 192.168.1.223
```
