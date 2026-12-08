#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 18084

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr = {0};
    struct timeval tv = {5, 0};
    char buf[100] = {0};

    if (argc != 2) {
        puts("Usage: ./udp_hello_client server_ip");
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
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

    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    if (sendto(sockfd, "Hello from Client", 17, 0,
               (struct sockaddr *) &server_addr, sizeof(server_addr)) != 17) {
        perror("sendto");
        close(sockfd);
        return 1;
    }

    if (recvfrom(sockfd, buf, sizeof(buf) - 1, 0, NULL, NULL) <= 0) {
        puts("No reply");
        close(sockfd);
        return 1;
    }

    printf("Server: %s\n", buf);
    close(sockfd);

    return 0;
}
