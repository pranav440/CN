# 16. UDP file transfer (script, text, audio, video)

Concept: UDP does not guarantee delivery. Application adds sequence numbers, data length, acknowledgement and retry.

Logic: Client reads 1024 bytes, sends datagram, waits 1 second for matching ACK, tries at most five times. Server writes only expected sequence. Zero-length payload terminates file.

SOCK_DGRAM. htonl/ntohl convert 32-bit fields. Sequence avoids duplicates. UDP connect selects peer but does not establish a reliable connection.

Notes: Use one file per run; use actual LAN IP for two PCs. This single-client lab protocol has finite retries, a final ACK linger, and no authentication or multi-client isolation. Packet struct uses ordinary Linux ABI with 8-byte header. Loss of all retries still causes transfer failure. Server waits for first packet indefinitely. Port 18083.

## Compile and execute

```text
gcc udp_file_server.c -o udp_file_server
gcc udp_file_client.c -o udp_file_client
printf "Hello UDP\n" > sample.txt
# Terminal 1
./udp_file_server udp_received.txt
# Terminal 2
./udp_file_client 127.0.0.1 sample.txt
cmp sample.txt udp_received.txt
```

## Practice example

```text
Client: File sent
Server: File received; waiting briefly for final retries
```

Sample output: udp_file_server.c

```text
UDP server waiting...
File received; waiting briefly for final retries
```

Sample output: udp_file_client.c

```text
File sent
```
