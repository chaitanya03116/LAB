
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int sock_fd;
    struct sockaddr_in server_addr;

    double angle, result;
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

    // Take angle from user
    printf("Enter angle in degrees: ");
    scanf("%lf", &angle);

    printf("Choose operation:\n");
    printf("s - Sine\n");
    printf("c - Cosine\n");
    printf("t - Tangent\n");

    printf("Enter choice: ");
    scanf(" %c", &op);

    // Send angle and operation
    send(sock_fd, &angle, sizeof(angle), 0);
    send(sock_fd, &op, sizeof(op), 0);

    // Receive result
    recv(sock_fd, &result, sizeof(result), 0);

    if (result == 999999)
        printf("Invalid operation or tangent is undefined.\n");
    else
        printf("Result = %.4lf\n", result);

    // Close socket
    close(sock_fd);

    return 0;
}
