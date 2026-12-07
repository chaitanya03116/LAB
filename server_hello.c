
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server_socket, client_socket;
    struct sockaddr_in server_address;
    char buffer[1024];

    // Step 1: Create TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Step 2: Initialize server address
    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Step 3: Bind socket to IP address and port
    if (bind(server_socket, (struct sockaddr *)&server_address,
             sizeof(server_address)) == -1)
    {
        perror("Bind failed");
        close(server_socket);
        exit(1);
    }

    // Step 4: Listen for client connection
    if (listen(server_socket, 5) == -1)
    {
        perror("Listen failed");
        close(server_socket);
        exit(1);
    }

    printf("Server is waiting for a client...\n");

    // Step 5: Accept client connection
    client_socket = accept(server_socket, NULL, NULL);

    if (client_socket == -1)
    {
        perror("Accept failed");
        close(server_socket);
        exit(1);
    }

    printf("Client connected successfully!\n");

    // Step 6: Receive message from client
    int n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

    if (n <= 0)
    {
        printf("Message not received.\n");
    }
    else
    {
        buffer[n] = '\0';
        printf("Message from client: %s\n", buffer);

        // Step 7: Send reply to client
        char reply[] = "Hello Client!";

        send(client_socket, reply, strlen(reply), 0);

        printf("Message sent to client: %s\n", reply);
    }

    // Step 8: Close sockets
    close(client_socket);
    close(server_socket);

    return 0;
}
