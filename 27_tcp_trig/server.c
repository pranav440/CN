#include <stdio.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 18114
#define PI 3.141592653589793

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

    int choice;
    double deg;
    double rad;
    double result = 0.0;

    if (sscanf(buf, "%d %lf", &choice, &deg) != 2 || choice < 1 || choice > 3) {
        close(client_fd);
        close(server_fd);
        return 1;
    }

    rad = deg * PI / 180.0;

    switch (choice) {
        case 1:
            result = sin(rad);
            break;

        case 2:
            result = cos(rad);
            break;

        case 3:
            result = tan(rad);
            break;
    }

    if (choice == 3 && fabs(cos(rad)) < 1e-12) {
        strcpy(buf, "Undefined");
    } else {
        snprintf(buf, sizeof(buf), "%.4f", result);
    }

    send(client_fd, buf, strlen(buf), 0);

    close(client_fd);
    close(server_fd);
    return 0;
}
