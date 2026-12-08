#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 18085

int main(int argc, char *argv[]) {
    if (argc != 3) {
        puts("Usage: ./calc_client tcp|udp server_ip");
        return 1;
    }

    int is_udp = (strcmp(argv[1], "udp") == 0);
    if (!is_udp && strcmp(argv[1], "tcp") != 0) {
        puts("Protocol must be tcp or udp");
        return 1;
    }

    int sock_type = is_udp ? SOCK_DGRAM : SOCK_STREAM;
    int sockfd = socket(AF_INET, sock_type, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[2], &server_addr.sin_addr) != 1) {
        puts("Invalid IP address");
        close(sockfd);
        return 1;
    }

    struct timeval tv = {5, 0};
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    double x, y;
    char op;
    char buf[100];

    printf("Enter expression (e.g. 4 + 7): ");
    if (scanf("%lf %c %lf", &x, &op, &y) != 3) {
        close(sockfd);
        return 1;
    }

    snprintf(buf, sizeof(buf), "%g %c %g", x, op, y);

    if (send(sockfd, buf, strlen(buf), 0) != (ssize_t) strlen(buf)) {
        perror("send");
        close(sockfd);
        return 1;
    }

    ssize_t n = recv(sockfd, buf, sizeof(buf) - 1, 0);
    if (n <= 0) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    buf[n] = '\0';
    puts(buf);

    close(sockfd);
    return 0;
}
