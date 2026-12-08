# 22. HTTP client-server demo

Concept: HTTP is request-response. Firefox can be the local client.

Logic: Receive HTTP request; parse method/path; return status line, headers, blank line, response body.

HTTP/1.0 closes connections by default, HTTP/1.1 persistent by default, HTTP/2 binary multiplexing over TCP, HTTP/3 QUIC. No standardized HTTP/1.2.

Notes: Minimal HTTP/1.0 close-after-response server; accepts a small HTTP/1.1 GET as well. It does not implement persistent HTTP/1.1, HTTP/2 binary frames, all status codes, or full official experiment 9. Uses one recv for a small request; not a general HTTP server.

## Compile and execute

```text
gcc http_server.c -o http_server
./http_server
# Open Firefox: http://127.0.0.1:18086/
# Restart server for /missing to observe 404.
```

## Practice example

```text
GET / -> HTTP 200 and Hello CN
GET /missing -> HTTP 404
```

Sample output: http_server.c

```text
Open http://127.0.0.1:18086/ in browser
HTTP 200
```
