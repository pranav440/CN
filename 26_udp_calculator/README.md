# UDP calculator

One request, one response over UDP datagrams.

```sh
gcc server.c -o server
gcc client.c -o client
# terminal 1
./server
# terminal 2
./client 127.0.0.1
```

Example: `4 + 7` -> `11.00`. Restart server for each request.
