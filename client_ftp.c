
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int client_socket;
    struct sockaddr_in server_address;
    char buffer[1024];
    int n;

    FILE *fp;

    // 1. Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // 2. Initialize server address
    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1",
              &server_address.sin_addr);

    // 3. Connect to server
    if (connect(client_socket,
                (struct sockaddr *)&server_address,
                sizeof(server_address)) == -1) {
        perror("Connection failed");
        close(client_socket);
        exit(1);
    }

    printf("Connected to server!\n");

    // 4. Open file to send
    fp = fopen("sample.txt", "rb");

    if (fp == NULL) {
        perror("File opening failed");
        close(client_socket);
        exit(1);
    }

    // 5. Read and send file data
    while ((n = fread(buffer, 1,
                      sizeof(buffer), fp)) > 0) {

        int sent = 0;

        // Send all bytes in the current chunk
        while (sent < n) {
            int bytes = send(client_socket,
                             buffer + sent,
                             n - sent, 0);

            if (bytes <= 0) {
                perror("File sending failed");
                fclose(fp);
                close(client_socket);
                exit(1);
            }

            sent += bytes;
        }
    }

    // 6. Check for file reading error
    if (ferror(fp)) {
        perror("File reading failed");
        fclose(fp);
        close(client_socket);
        exit(1);
    }

    printf("File sent successfully!\n");

    // 7. Tell server that sending is complete
    fclose(fp);
    shutdown(client_socket, SHUT_WR);

    // 8. Close socket
    close(client_socket);

    return 0;
}
