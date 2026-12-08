#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18082

int main(int argc, char *argv[]) {
    FILE *fp;
    int sockfd;
    struct sockaddr_in server_addr = {0};
    char buf[1024];
    size_t n;

    if (argc != 3) {
        puts("Usage: ./tcp_file_client server_ip input_file");
        return 1;
    }

    fp = fopen(argv[2], "rb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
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

    while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
        size_t sent_total = 0;

        while (sent_total < n) {
            ssize_t k = send(sockfd, buf + sent_total, n - sent_total, 0);
            if (k <= 0) {
                perror("send");
                fclose(fp);
                close(sockfd);
                return 1;
            }
            sent_total += (size_t) k;
        }
    }

    if (ferror(fp)) {
        fclose(fp);
        close(sockfd);
        return 1;
    }

    fclose(fp);

    if (shutdown(sockfd, SHUT_WR) < 0) {
        perror("shutdown");
        close(sockfd);
        return 1;
    }

    if (recv(sockfd, buf, sizeof(buf), 0) <= 0) {
        perror("recv");
        close(sockfd);
        return 1;
    }

    puts("File sent; server confirmed");
    close(sockfd);

    return 0;
}
