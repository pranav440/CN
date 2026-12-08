#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18081

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr = {0};
    char buf[100] = {0};

    if (argc != 2) {
        puts("Usage: ./hello_client server_ip");
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
        puts("Invalid IP address");
        close(sockfd);
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    if (send(sockfd, "Hello from Client", 17, 0) != 17) {
        perror("send");
        close(sockfd);
        return 1;
    }

    if (recv(sockfd, buf, sizeof(buf) - 1, 0) <= 0) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    printf("Server says: %s\n", buf);

    close(sockfd);
    return 0;
}
