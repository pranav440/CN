#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 18113

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr = {0};
    struct timeval tv = {5, 0};
    const char *ip = (argc > 1) ? argv[1] : "127.0.0.1";
    char buf[100] = {0};

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip, &server_addr.sin_addr) != 1) {
        puts("Invalid IP address");
        close(sockfd);
        return 1;
    }

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    double x, y;
    char op;

    printf("Enter expression (e.g. 4 + 7): ");
    if (scanf("%lf %c %lf", &x, &op, &y) != 3) {
        close(sockfd);
        return 1;
    }

    snprintf(buf, sizeof(buf), "%g %c %g", x, op, y);

    if (sendto(sockfd, buf, strlen(buf), 0,
               (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("sendto");
        close(sockfd);
        return 1;
    }

    int n = (int) recvfrom(sockfd, buf, sizeof(buf) - 1, 0, NULL, NULL);
    if (n <= 0) {
        perror("recvfrom");
        close(sockfd);
        return 1;
    }

    buf[n] = '\0';
    printf("Result: %s\n", buf);

    close(sockfd);
    return 0;
}
