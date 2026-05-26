#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090

int main() {

    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    char buffer[1024] = {0};

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created successfully\n");

    // Configure address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket
    if(bind(server_fd,
       (struct sockaddr *)&address,
       sizeof(address)) < 0) {

        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Bind successful\n");

    // Listen
    if(listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for client...\n");

    // Accept connection
    new_socket = accept(server_fd,
                 (struct sockaddr *)&address,
                 (socklen_t*)&addrlen);

    if(new_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected!\n");

    while(1) {

        memset(buffer, 0, sizeof(buffer));

        read(new_socket, buffer, 1024);

        printf("Client: %s\n", buffer);

        printf("Server: ");

        fgets(buffer, 1024, stdin);

        send(new_socket, buffer, strlen(buffer), 0);
    }

    close(new_socket);
    close(server_fd);

    return 0;
}
