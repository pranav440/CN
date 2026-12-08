#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18110

int main(void) {
    int server_fd, client_fd;
    int opt = 1;
    struct sockaddr_in server_addr = {0};
    char buf[100] = {0};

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

    puts("Waiting...");
    fflush(stdout);

    if (listen(server_fd, 1) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        close(server_fd);
        return 1;
    }

    if (recv(client_fd, buf, sizeof(buf) - 1, 0) <= 0) {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    int x, y;
    if (sscanf(buf, "%d %d", &x, &y) != 2) {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    int temp = x;
    x = y;
    y = temp;

    snprintf(buf, sizeof(buf), "%d %d", x, y);
    send(client_fd, buf, strlen(buf), 0);

    close(client_fd);
    close(server_fd);
    return 0;
}
