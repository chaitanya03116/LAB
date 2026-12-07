
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server_socket, client_socket;
    struct sockaddr_in server_address;
    char buffer[1024];
    int n;

    FILE *fp;

    // 1. Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2. Initialize server address
    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // 3. Bind socket
    if (bind(server_socket,
             (struct sockaddr *)&server_address,
             sizeof(server_address)) == -1) {
        perror("Bind failed");
        close(server_socket);
        exit(1);
    }

    // 4. Listen for client
    listen(server_socket, 5);

    printf("Server waiting for client...\n");

    // 5. Accept client connection
    client_socket = accept(server_socket, NULL, NULL);

    if (client_socket == -1) {
        perror("Accept failed");
        close(server_socket);
        exit(1);
    }

    printf("Client connected!\n");

    // 6. Open file to store received data
    fp = fopen("received.txt", "wb");

    if (fp == NULL) {
        perror("File opening failed");
        close(client_socket);
        close(server_socket);
        exit(1);
    }

    // 7. Receive file data
    while ((n = recv(client_socket, buffer,
                     sizeof(buffer), 0)) > 0) {

        fwrite(buffer, 1, n, fp);
    }

    if (n < 0) {
        perror("File receiving failed");
    }

    // 8. Close file and sockets
    fclose(fp);
    close(client_socket);
    close(server_socket);

    if (n < 0) {
        remove("received.txt");
        return 1;
    }

    printf("File received successfully!\n");

    return 0;
}
