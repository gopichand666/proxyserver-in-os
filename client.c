#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 8192

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char url[1024], buffer[BUFFER_SIZE];

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("Socket error");
        exit(1);
    }

    // Configure server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(1);
    }

    printf("Enter the URL (with http/https): ");
    scanf("%s", url);

    // Send URL
    send(client_socket, url, strlen(url), 0);

    // Prepare filename
    char filename[256];
    snprintf(filename, sizeof(filename), "%s.html", strrchr(url, '/') ? strrchr(url, '/') + 1 : "index");
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("File creation failed");
        close(client_socket);
        exit(1);
    }

    // Receive data and write to file
    ssize_t bytes;
    while ((bytes = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(buffer, 1, bytes, fp);
    }

    fclose(fp);
    close(client_socket);

    printf("[+] Saved output as %s\n", filename);
    return 0;
}
