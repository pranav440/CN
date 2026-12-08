#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18111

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

    int x, y;
    if (sscanf(buf, "%d %d", &x, &y) != 2) {
        close(sockfd);
        return 1;
    }

    int temp = x;
    x = y;
    y = temp;

    snprintf(buf, sizeof(buf), "%d %d", x, y);
    sendto(sockfd, buf, strlen(buf), 0, (struct sockaddr *) &peer, peer_len);

    close(sockfd);
    return 0;
}
