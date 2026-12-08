# Computer Networks (CN) Practicals in C

Collection of 30 Computer Networks lab programs and command references in C for Linux/Ubuntu.

## Structure

| # | Folder | Topic |
|---|---|---|
| 01 | [01_network_commands](./01_network_commands) | Linux networking commands (`ping`, `traceroute`, `ss`, `tcpdump`, etc.) |
| 02 | [02_ip_class](./02_ip_class) | IPv4 class and address type detection |
| 03 | [03_tcp_hello](./03_tcp_hello) | TCP client-server hello message |
| 04 | [04_crc](./04_crc) | CRC error detection (16-bit ASCII, generator `10011`) |
| 05 | [05_hamming](./05_hamming) | Hamming(21,16) single-bit error detection and correction |
| 06 | [06_byte_count](./06_byte_count) | Byte count framing |
| 07 | [07_byte_stuffing](./07_byte_stuffing) | Flag byte framing with byte stuffing |
| 08 | [08_bit_stuffing](./08_bit_stuffing) | HDLC bit stuffing (`01111110`) |
| 09 | [09_fhss](./09_fhss) | Frequency Hopping Spread Spectrum (FHSS) simulation |
| 10 | [10_dsss](./10_dsss) | Direct Sequence Spread Spectrum (DSSS) simulation |
| 11 | [11_stop_wait](./11_stop_wait) | Stop-and-Wait, ARQ, and 1-bit sliding window simulation |
| 12 | [12_sliding_window](./12_sliding_window) | Go-Back-N and Selective Repeat timing simulation |
| 13 | [13_flsm](./13_flsm) | Fixed Length Subnet Masking (FLSM) |
| 14 | [14_vlsm](./14_vlsm) | Variable Length Subnet Masking (VLSM) |
| 15 | [15_tcp_file](./15_tcp_file) | TCP binary file transfer |
| 16 | [16_udp_file](./16_udp_file) | UDP file transfer with sequence numbers and ACKs |
| 17 | [17_routing](./17_routing) | Shortest path routing (Dijkstra and Bellman-Ford) |
| 18 | [18_wireshark](./18_wireshark) | Ethernet / IPv4 / TCP / UDP hex frame parser |
| 19 | [19_line_coding](./19_line_coding) | Line coding schemes (Unipolar, NRZ-L, NRZ-I, AMI, Manchester, Diff. Manchester) |
| 20 | [20_udp_hello](./20_udp_hello) | UDP client-server hello message |
| 21 | [21_calculator_common](./21_calculator_common) | Combined TCP/UDP arithmetic calculator |
| 22 | [22_http_basic](./22_http_basic) | Basic HTTP/1.0 server |
| 23 | [23_tcp_swap](./23_tcp_swap) | TCP integer swap server and client |
| 24 | [24_udp_swap](./24_udp_swap) | UDP integer swap server and client |
| 25 | [25_tcp_calculator](./25_tcp_calculator) | TCP arithmetic calculator |
| 26 | [26_udp_calculator](./26_udp_calculator) | UDP arithmetic calculator |
| 27 | [27_tcp_trig](./27_tcp_trig) | TCP trigonometric calculator (`sin`, `cos`, `tan`) |
| 28 | [28_bgp](./28_bgp) | BGP AS-path loop detection and shortest path selection |
| 29 | [29_ospf](./29_ospf) | OSPF shortest path simulation (Dijkstra) |
| 30 | [30_rip](./30_rip) | RIP hop-count simulation (Bellman-Ford) |

## How to Compile and Run

Open the folder you want and compile with `gcc`:

```bash
gcc program.c -o program
./program
```

For `27_tcp_trig/server.c`, link the math library:

```bash
gcc server.c -o server -lm
```

For client/server programs, open two terminals and start the server first, then run the client using `127.0.0.1` (or the server's LAN IP across two machines).
