# 03. TCP Hello (client and server)

Concept: TCP gives reliable ordered bytes; client connects and server accepts.

Logic: Server: socket -> bind -> listen -> accept -> recv -> send -> close. Client: socket -> connect -> send -> recv -> close.

AF_INET = IPv4; SOCK_STREAM = TCP; htons converts port to network order; accept returns new connected socket; handshake SYN, SYN-ACK, ACK.

Notes: Same PC: loopback. Two PCs: server hostname -I, use its reachable LAN address in client command. Port 18081 chosen to avoid common 8080 conflicts. One send/recv per short message is a classroom simplification; TCP does not preserve message boundaries.

## Compile and execute

```text
gcc hello_server.c -o hello_server
gcc hello_client.c -o hello_client
# Terminal 1
./hello_server
# Terminal 2
./hello_client 127.0.0.1
```

## Practice example

```text
Server: Client says: Hello from Client
Client: Server says: Hello from Server
```

Sample output: hello_server.c

```text
Server waiting...
Client says: Hello from Client
```

Sample output: hello_client.c

```text
Server says: Hello from Server
```
