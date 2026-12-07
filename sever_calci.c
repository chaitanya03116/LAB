
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int sock_fd, new_sock;
    struct sockaddr_in server_addr;

    float a, b, result;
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

    // Receive numbers and operator
    recv(new_sock, &a, sizeof(a), 0);
    recv(new_sock, &b, sizeof(b), 0);
    recv(new_sock, &op, sizeof(op), 0);

    // Perform calculation
    switch(op)
    {
        case '+':
            result = a + b;
            break;

        case '-':
            result = a - b;
            break;

        case '*':
            result = a * b;
            break;

        case '/':
            if(b == 0)
            {
                printf("Division by zero is not allowed!\n");
                result = 0;
            }
            else
                result = a / b;
            break;

        default:
            result = 0;
    }

    // Send result to client
    send(new_sock, &result, sizeof(result), 0);

    printf("Result sent to client: %.2f\n", result);

    // Close sockets
    close(new_sock);
    close(sock_fd);

    return 0;
}
