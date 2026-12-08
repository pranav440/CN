#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18113

int main(void) {
    int sockfd;
    int opt = 1;
    struct sockaddr_in server_addr = {0}, peer;
    socklen_t peer_len = sizeof(peer);
    char buf[100] = {0};

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    puts("Waiting...");
    fflush(stdout);

    if (recvfrom(sockfd, buf, sizeof(buf) - 1, 0,
                 (struct sockaddr *) &peer, &peer_len) <= 0) {
        perror("recvfrom");
        close(sockfd);
        return 1;
    }

    double x, y;
    double result = 0.0;
    char op;

    if (sscanf(buf, "%lf %c %lf", &x, &op, &y) != 3) {
        close(sockfd);
        return 1;
    }

    if (op == '/' && y == 0) {
        strcpy(buf, "Divide by zero");
    } else if (op != '+' && op != '-' && op != '*' && op != '/') {
        strcpy(buf, "Invalid operator");
    } else {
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
                result = x / y;
                break;
        }

        snprintf(buf, sizeof(buf), "%.2f", result);
    }

    sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *) &peer, peer_len);

    close(sockfd);
    return 0;
}
