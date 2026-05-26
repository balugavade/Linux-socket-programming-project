#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9090

int main() {

    int sock = 0;
    struct sockaddr_in serv_addr;

    char buffer[1024] = {0};

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock < 0) {
        printf("Socket creation error\n");
        return -1;
    }

    printf("Socket created\n");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IP address
    inet_pton(AF_INET,
              "127.0.0.1",
              &serv_addr.sin_addr);

    // Connect to server
    if(connect(sock,
       (struct sockaddr *)&serv_addr,
       sizeof(serv_addr)) < 0) {

        printf("Connection Failed\n");
        return -1;
    }

    printf("Connected to server!\n");

    while(1) {

        printf("Client: ");

        fgets(buffer, 1024, stdin);

        send(sock, buffer, strlen(buffer), 0);

        memset(buffer, 0, sizeof(buffer));

        read(sock, buffer, 1024);

        printf("Server: %s\n", buffer);
    }

    close(sock);

    return 0;
}
