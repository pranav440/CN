#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18082

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    int opt = 1;
    struct sockaddr_in server_addr = {0};
    FILE *fp;
    char buf[1024];
    ssize_t n;

    if (argc != 2) {
        puts("Usage: ./tcp_file_server output_file");
        return 1;
    }

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 1) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    puts("Server waiting...");
    fflush(stdout);

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    fp = fopen(argv[1], "wb");
    if (!fp) {
        perror("fopen");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    while ((n = recv(client_fd, buf, sizeof(buf), 0)) > 0) {
        if (fwrite(buf, 1, (size_t) n, fp) != (size_t) n) {
            perror("fwrite");
            fclose(fp);
            close(client_fd);
            close(server_fd);
            return 1;
        }
    }

    if (n < 0 || fclose(fp) != 0) {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    if (send(client_fd, "OK", 2, 0) != 2) {
        perror("send");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    puts("File received");
    close(client_fd);
    close(server_fd);

    return 0;
}
