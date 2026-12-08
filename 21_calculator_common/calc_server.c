#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18085

int main(int argc, char *argv[]) {
    if (argc != 2) {
        puts("Usage: ./calc_server tcp|udp");
        return 1;
    }

    int is_udp = (strcmp(argv[1], "udp") == 0);
    if (!is_udp && strcmp(argv[1], "tcp") != 0) {
        puts("Protocol must be tcp or udp");
        return 1;
    }

    int sock_type = is_udp ? SOCK_DGRAM : SOCK_STREAM;
    int server_fd = socket(AF_INET, sock_type, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in server_addr = {0}, peer;
    socklen_t peer_len = sizeof(peer);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    puts("Calculator server waiting");
    fflush(stdout);

    int client_fd = server_fd;
    char buf[100] = {0};
    char reply[100];
    ssize_t n;

    if (is_udp) {
        n = recvfrom(server_fd, buf, sizeof(buf) - 1, 0, (struct sockaddr *) &peer, &peer_len);
    } else {
        if (listen(server_fd, 1) < 0) {
            perror("listen");
            close(server_fd);
            return 1;
        }

        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            close(server_fd);
            return 1;
        }

        n = recv(client_fd, buf, sizeof(buf) - 1, 0);
    }

    if (n <= 0) {
        if (!is_udp) {
            close(client_fd);
        }
        close(server_fd);
        return 1;
    }

    double x, y;
    double result = 0.0;
    char op;
    int valid = 1;

    if (sscanf(buf, "%lf %c %lf", &x, &op, &y) != 3) {
        valid = 0;
    }

    if (valid) {
        switch (op) {
            case '+':
                result = x + y;
                break;

            case '-':
                result = x - y;
                break;

            case '*':
                result = x * y;
                break;

            case '/':
                if (y == 0) {
                    valid = 0;
                } else {
                    result = x / y;
                }
                break;

            default:
                valid = 0;
                break;
        }
    }

    if (valid) {
        snprintf(reply, sizeof(reply), "Result: %.2f", result);
    } else {
        strcpy(reply, "Invalid operation");
    }

    if (is_udp) {
        sendto(server_fd, reply, strlen(reply), 0, (struct sockaddr *) &peer, peer_len);
    } else {
        send(client_fd, reply, strlen(reply), 0);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
