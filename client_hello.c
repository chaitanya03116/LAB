
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int client_socket;
    struct sockaddr_in server_address;
    char buffer[1024];

    // Step 1: Create TCP socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket == -1)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Step 2: Initialize server address
    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);

    // Step 3: Set server IP address
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);

    // Step 4: Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_address,
                sizeof(server_address)) == -1)
    {
        perror("Connection failed");
        close(client_socket);
        exit(1);
    }

    printf("Connected to server successfully!\n");

    // Step 5: Send Hello message to server
    char message[] = "Hello Server!";

    send(client_socket, message, strlen(message), 0);

    printf("Message sent to server: %s\n", message);

    // Step 6: Receive reply from server
    int n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

    if (n <= 0)
    {
        printf("Reply not received.\n");
    }
    else
    {
        buffer[n] = '\0';
        printf("Message from server: %s\n", buffer);
    }

    // Step 7: Close socket
    close(client_socket);

    return 0;
}
