# 13. Fixed Length Subnetting (FLSM)

Concept: All subnets get the same prefix and size. Borrow enough bits so 2^bits >= required subnets.

Logic: Pack IP into 32 bits, mask original network, compute new prefix and block size, list network/broadcast and usable range.

Network ID = IP & mask. Broadcast = network + block - 1. Conventional usable hosts = 2^h - 2.

Notes: Limits to /30 and larger blocks (ordinary subnets), not /31 or /32. Lists requested subnets; spare equal-sized blocks may remain.

## Compile and execute

```text
gcc flsm.c -o flsm
./flsm
```

## Practice example

```text
192.168.1.0 24
4
New prefix /26; mask 255.255.255.192
Ranges: .0-.63, .64-.127, .128-.191, .192-.255
```

Sample output: flsm.c

```text
IPv4 and original prefix: Number of equal subnets: New prefix /26; mask 255.255.255.192
Subnet 1: 192.168.1.0 - 192.168.1.63 | usable 192.168.1.1 - 192.168.1.62
Subnet 2: 192.168.1.64 - 192.168.1.127 | usable 192.168.1.65 - 192.168.1.126
Subnet 3: 192.168.1.128 - 192.168.1.191 | usable 192.168.1.129 - 192.168.1.190
Subnet 4: 192.168.1.192 - 192.168.1.255 | usable 192.168.1.193 - 192.168.1.254
```
