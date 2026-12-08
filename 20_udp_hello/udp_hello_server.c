#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18084

int main(void) {
    int sockfd;
    struct sockaddr_in server_addr = {0}, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buf[100] = {0};

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    puts("UDP server waiting");
    fflush(stdout);

    if (recvfrom(sockfd, buf, sizeof(buf) - 1, 0,
                 (struct sockaddr *) &client_addr, &client_len) <= 0) {
        perror("recvfrom");
        close(sockfd);
        return 1;
    }

    printf("Client: %s\n", buf);

    if (sendto(sockfd, "Hello from Server", 17, 0,
               (struct sockaddr *) &client_addr, client_len) != 17) {
        perror("sendto");
        close(sockfd);
        return 1;
    }

    close(sockfd);
    return 0;
}
