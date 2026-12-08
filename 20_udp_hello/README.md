# 20. UDP Hello

Concept: UDP sends datagrams directly, no listen/accept handshake.

Logic: Server socket, bind, recvfrom, sendto. Client socket, sendto, recvfrom.

SOCK_DGRAM, sendto and recvfrom, optional app-level timeout.

Notes: Single datagram exchange; no retransmission. Port 18084.

## Compile and execute

```text
gcc udp_hello_server.c -o udp_hello_server
gcc udp_hello_client.c -o udp_hello_client
# Terminal 1
./udp_hello_server
# Terminal 2
./udp_hello_client 127.0.0.1
```

## Practice example

```text
Client: Hello from Client (server)
Server: Hello from Server (client)
```

Sample output: udp_hello_server.c

```text
UDP server waiting
Client: Hello from Client
```

Sample output: udp_hello_client.c

```text
Server: Hello from Server
```
