# 18. Wireshark Ethernet, IP, TCP and UDP analysis

Concept: Wireshark decodes layered headers; this C parser reads captured Ethernet frame bytes.

Logic: Capture on authorized wired interface; choose Ethernet IPv4 TCP/UDP packet; copy the complete packet bytes as hex stream from Packet Bytes pane; paste into program then Ctrl+D.

Ethernet MAC=48 bits; IPv4 IHL*4; TCP protocol 6, UDP 17; TCP header >=20, UDP header 8; EtherType 0x0800 IPv4.

Notes: Wireshark display filters: eth, ip, tcp, udp, tcp.port == 18081, udp.port == 18083. Actual interface must have Ethernet link-layer header (not raw IP or Linux cooked capture); synthetic sample has placeholder checksums. Parser supports IPv4 and single VLAN tag, not IPv6. On same PC loopback capture shows TCP/UDP but is not evidence of actual wired LAN traffic. Capture on authorized LAN for wired demonstration.

## Compile and execute

```text
gcc packet.c -o packet
./packet
# Paste hex bytes then Enter and Ctrl+D.
# Or save hex in packet.hex and run: ./packet < packet.hex
```

## Practice example

```text
Synthetic parser example (not a real capture):
00112233445566778899aabb08004500001c0000000040110000c0a80101c0a801023039003500080000
EtherType 0x0800; IPv4 protocol 17; UDP src 12345 dst 53, length 8.
```

Sample output: packet.c

```text
Paste Ethernet frame hex; finish with Ctrl+D:
Destination MAC: 00:11:22:33:44:55
Source MAC: 66:77:88:99:AA:BB
EtherType: 0x0800
IPv4 IHL=20 Total=28 TTL=64 Protocol=17
Source IP: 192.168.1.1
Destination IP: 192.168.1.2
UDP src=12345 dst=53 length=8 checksum=0x0000
```

## Start in Wireshark
Capture authorized local traffic on the wired interface (Ethernet headers). Use `tcp` or `udp` display filters. Select a packet, copy frame bytes as hex stream (no offsets), paste into `packet.hex`. Compile `gcc packet.c -o packet`, run `./packet < packet.hex`. Provided sample.hex is synthetic TCP frame bytes, not a live capture. Parser covers Ethernet II, IPv4 and TCP/UDP; not IPv6, loopback link types or arbitrary encapsulations.
