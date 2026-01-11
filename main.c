#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define MAX_QUEUED_CONNECTIONS 5

int server_socket_fd = -1;
int client_connection_socket_fd = -1;

void closeserver() {
    printf("\nPreparing to cleanup\n");
    if (close(server_socket_fd) < 0) {
        printf("Failed to close server socket\n");
    }
    printf("Succesfully closed server socket\n");

}

void closeclient() {
    if (close(client_connection_socket_fd) < 0) {
        printf("Failed to close client connection socket\n");
    }
    printf("Succesfully closed client connection socket\n");
}

int main() {
    printf("Creating and opening TCP socket\n");

    server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }
    atexit(closeserver);

    const int allow_port_reuse_opt = 1;
    if (setsockopt(server_socket_fd, SOL_SOCKET, SO_REUSEADDR, &allow_port_reuse_opt, sizeof(allow_port_reuse_opt)) < 0) {
        perror("Failed to apply socket options");
        exit(EXIT_FAILURE);
    }

    const struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)  // convert from host to network order (endian)
    };

    printf("Binding socket to port: %d\n", PORT);

    if (bind(server_socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0){
        perror("Failed to bind socket to port");
        exit(EXIT_FAILURE);
    }

    printf("Listen for connection on socket\n");

    if (listen(server_socket_fd, MAX_QUEUED_CONNECTIONS) < 0) {
        perror("Failed to listen");
        exit(EXIT_FAILURE);
    }

    client_connection_socket_fd = accept(server_socket_fd, NULL, NULL);
    if (client_connection_socket_fd < 0) {
        perror("Failed to accept client");
        exit(EXIT_FAILURE);
    }
    atexit(closeclient);

    const char* message = "HTTP/1.1 200 OK\r\n\r\n";
    if (send(client_connection_socket_fd, (void*)message, strlen(message), 0) < 0) {
        perror("Failed to send message to client");
        exit(EXIT_FAILURE);
    }

    printf("SUCCESS!\n");

    exit(EXIT_SUCCESS);
}
