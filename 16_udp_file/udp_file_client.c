#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 18083
#define SIZE 1024

typedef struct {
    uint32_t seq;
    uint32_t len;
    char data[SIZE];
} Packet;

int main(int argc, char *argv[]) {
    FILE *fp;
    int sockfd;
    struct sockaddr_in server_addr = {0};
    struct timeval tv = {1, 0};
    uint32_t seq = 0;
    uint32_t ack;
    Packet pkt;

    if (argc != 3) {
        puts("Usage: ./udp_file_client server_ip input_file");
        return 1;
    }

    fp = fopen(argv[2], "rb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        fclose(fp);
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
        puts("Invalid IP address");
        fclose(fp);
        close(sockfd);
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        fclose(fp);
        close(sockfd);
        return 1;
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("setsockopt");
        fclose(fp);
        close(sockfd);
        return 1;
    }

    while (1) {
        size_t n = fread(pkt.data, 1, SIZE, fp);
        if (ferror(fp)) {
            fclose(fp);
            close(sockfd);
            return 1;
        }

        pkt.seq = htonl(seq);
        pkt.len = htonl((uint32_t) n);

        int acked = 0;
        for (int attempt = 0; attempt < 5; attempt++) {
            if (send(sockfd, &pkt, 8 + n, 0) != (ssize_t) (8 + n)) {
                perror("send");
                fclose(fp);
                close(sockfd);
                return 1;
            }

            if (recv(sockfd, &ack, sizeof(ack), 0) == 4 && ntohl(ack) == seq) {
                acked = 1;
                break;
            }

            puts("Timeout: retry");
        }

        if (!acked) {
            puts("Transfer failed");
            fclose(fp);
            close(sockfd);
            return 1;
        }

        if (n == 0) {
            break;
        }

        seq++;
    }

    fclose(fp);
    close(sockfd);
    puts("File sent");

    return 0;
}
