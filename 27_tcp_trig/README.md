# TCP trig

One request, one response. Classroom example; TCP message framing/partial I/O not fully handled.

```sh
gcc server.c -o server -lm
gcc client.c -o client
# terminal 1
./server
# terminal 2
./client 127.0.0.1
```
Example: 1 30 -> 0.5000. Restart server for each request.
