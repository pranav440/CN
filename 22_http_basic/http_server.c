#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18086

int main(void) {
    int server_fd, client_fd;
    int opt = 1;
    struct sockaddr_in server_addr = {0};

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 1) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    puts("Open http://127.0.0.1:18086/ in browser");
    fflush(stdout);

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    char req[4096] = {0};
    char method[16], path[256], version[16];
    char reply[512];

    if (recv(client_fd, req, sizeof(req) - 1, 0) <= 0) {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    int status = 400;
    const char *reason = "Bad Request";
    const char *body = "Bad request\n";

    if (sscanf(req, "%15s %255s %15s", method, path, version) == 3) {
        if (strcmp(method, "GET") != 0) {
            status = 405;
            reason = "Method Not Allowed";
            body = "GET only\n";
        } else if (strcmp(path, "/") == 0) {
            status = 200;
            reason = "OK";
            body = "Hello CN\n";
        } else {
            status = 404;
            reason = "Not Found";
            body = "Not found\n";
        }
    }

    snprintf(reply, sizeof(reply),
             "HTTP/1.0 %d %s\r\n"
             "Content-Type: text/plain\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n\r\n%s",
             status, reason, strlen(body), body);

    send(client_fd, reply, strlen(reply), 0);
    printf("HTTP %d\n", status);

    close(client_fd);
    close(server_fd);
    return 0;
}
