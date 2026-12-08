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
    int sockfd;
    struct sockaddr_in server_addr = {0}, peer;
    socklen_t peer_len = sizeof(peer);
    FILE *fp;
    uint32_t expected = 0;
    Packet pkt;

    if (argc != 2) {
        puts("Usage: ./udp_file_server output_file");
        return 1;
    }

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

    fp = fopen(argv[1], "wb");
    if (!fp) {
        perror("fopen");
        close(sockfd);
        return 1;
    }

    puts("UDP server waiting...");
    fflush(stdout);

    while (1) {
        peer_len = sizeof(peer);
        ssize_t n = recvfrom(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *) &peer, &peer_len);
        if (n < 0) {
            fclose(fp);
            close(sockfd);
            return 1;
        }

        if (n < 8) {
            continue;
        }

        uint32_t seq = ntohl(pkt.seq);
        uint32_t len = ntohl(pkt.len);

        if (len > SIZE || n != 8 + (ssize_t) len || seq > expected) {
            continue;
        }

        if (seq == expected && len > 0) {
            if (fwrite(pkt.data, 1, len, fp) != len) {
                fclose(fp);
                close(sockfd);
                return 1;
            }
            expected++;
        }

        uint32_t ack = htonl(seq);

        if (seq == expected && len == 0) {
            if (fclose(fp) != 0) {
                close(sockfd);
                return 1;
            }

            /* Wait briefly after EOF so the client can retry if the final ACK is lost */
            struct timeval tv = {6, 0};
            setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

            sendto(sockfd, &ack, sizeof(ack), 0, (struct sockaddr *) &peer, peer_len);
            puts("File received; waiting briefly for final retries");
            fflush(stdout);

            while (1) {
                struct sockaddr_in from;
                socklen_t from_len = sizeof(from);

                n = recvfrom(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *) &from, &from_len);
                if (n < 0) {
                    break;
                }

                if (n == 8 && ntohl(pkt.seq) == seq && ntohl(pkt.len) == 0 &&
                    from.sin_port == peer.sin_port &&
                    from.sin_addr.s_addr == peer.sin_addr.s_addr) {
                    sendto(sockfd, &ack, sizeof(ack), 0, (struct sockaddr *) &peer, peer_len);
                }
            }

            break;
        }

        sendto(sockfd, &ack, sizeof(ack), 0, (struct sockaddr *) &peer, peer_len);
    }

    close(sockfd);
    return 0;
}
