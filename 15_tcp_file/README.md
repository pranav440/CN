# 15. TCP file transfer (text, audio, video)

Concept: TCP reliably sends a byte stream; binary file I/O works for any file format.

Logic: Server recv -> fwrite until EOF. Client fread -> send all bytes -> shutdown write side -> wait for confirmation.

rb/wb = binary read/write. fread returns bytes with size=1. recv=0 indicates TCP EOF. shutdown(SHUT_WR) allows reading response after finishing send.

Notes: Use distinct source and destination names. For audio/video substitute existing local files. Single client; small confirmation message; close on fatal errors. Port 18082.

## Compile and execute

```text
gcc tcp_file_server.c -o tcp_file_server
gcc tcp_file_client.c -o tcp_file_client
printf "Hello CN\n" > sample.txt
# Terminal 1
./tcp_file_server received.txt
# Terminal 2
./tcp_file_client 127.0.0.1 sample.txt
cmp sample.txt received.txt
```

## Practice example

```text
Server: File received
Client: File sent; server confirmed
cmp prints nothing when identical.
```

Sample output: tcp_file_server.c

```text
Server waiting...
File received
```

Sample output: tcp_file_client.c

```text
File sent; server confirmed
```
