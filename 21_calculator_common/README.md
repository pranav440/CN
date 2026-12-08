# 21. TCP and UDP arithmetic calculator

Concept: A client sends an expression, server calculates and sends result.

Logic: Choose tcp or udp at execution. Client sends formatted expression; server parses with sscanf and switch-case.

sscanf parses a string; snprintf creates response; divide-by-zero invalid. UDP connect only selects peer.

Notes: Original assignments have separate TCP/UDP programs; shared template is a supplemental simplification. One request per execution. Not trigonometric calculator.

## Compile and execute

```text
gcc calc_server.c -o calc_server
gcc calc_client.c -o calc_client
# Terminal 1
./calc_server tcp
# Terminal 2
./calc_client tcp 127.0.0.1
# Repeat with udp in both terminals.
```

## Practice example

```text
4 + 7
Result: 11.00
```

Sample output: calc_server.c

```text
Calculator server waiting
```

Sample output: calc_client.c

```text
Enter expression (e.g. 4 + 7): Result: 11.00
```
