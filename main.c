#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
int socket_fd = -1;

void closesocket() {
    printf("Closing socket\n");
    close(socket_fd);
}

int main() {
    printf("Creating and opening TCP socket\n");

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }
    atexit(closesocket);

    const int allow_port_reuse_opt = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &allow_port_reuse_opt, sizeof(allow_port_reuse_opt)) < 0) {
        perror("Failed to apply socket options");
        exit(EXIT_FAILURE);
    }

    const struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)  // convert from host to network order (endian)
    };

    printf("Binding socket to port: %d\n", PORT);

    if (bind(socket_fd, (struct sockaddr*)&address, sizeof(address)) < 0){
        perror("Failed to bind socket to port");
        exit(EXIT_FAILURE);
    }

    printf("SUCCESS!\n");

    exit(EXIT_SUCCESS);
}
