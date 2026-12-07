
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sock_fd;
    struct sockaddr_in server_addr;

    float a, b, result;
    char op;

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1",
              &server_addr.sin_addr);

    // Connect to server
    connect(sock_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr));

    // Take input from user
    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter second number: ");
    scanf("%f", &b);

    printf("Enter operator (+, -, *, /): ");
    scanf(" %c", &op);

    // Send data to server
    send(sock_fd, &a, sizeof(a), 0);
    send(sock_fd, &b, sizeof(b), 0);
    send(sock_fd, &op, sizeof(op), 0);

    // Receive result
    recv(sock_fd, &result, sizeof(result), 0);

    printf("Result = %.2f\n", result);

    // Close socket
    close(sock_fd);

    return 0;
}
