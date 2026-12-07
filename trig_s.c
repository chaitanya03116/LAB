
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PI 3.14159265

int main()
{
    int sock_fd, new_sock;
    struct sockaddr_in server_addr;

    double angle, radians, result;
    char op;

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(sock_fd, (struct sockaddr *)&server_addr,
         sizeof(server_addr));

    // Listen for client
    listen(sock_fd, 5);

    printf("Server waiting for client...\n");

    // Accept connection
    new_sock = accept(sock_fd, NULL, NULL);

    printf("Client connected!\n");

    // Receive angle and operation
    recv(new_sock, &angle, sizeof(angle), 0);
    recv(new_sock, &op, sizeof(op), 0);

    // Convert degrees into radians
    radians = angle * PI / 180.0;

    // Perform trigonometric calculation
    switch(op)
    {
        case 's':
            result = sin(radians);
            break;

        case 'c':
            result = cos(radians);
            break;

        case 't':
            if (fabs(cos(radians)) < 1e-10)
            {
                printf("Tangent is undefined for this angle.\n");
                result = 999999;
            }
            else
                result = tan(radians);
            break;

        default:
            result = 999999;
    }

    // Send result to client
    send(new_sock, &result, sizeof(result), 0);

    printf("Result sent to client: %.4lf\n", result);

    // Close sockets
    close(new_sock);
    close(sock_fd);

    return 0;
}
