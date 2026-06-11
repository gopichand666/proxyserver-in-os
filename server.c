#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void *handle_client(void *client_socket_ptr) {
    int client_socket = *(int *)client_socket_ptr;
    free(client_socket_ptr);
    char url[1024], command[2048], buffer[BUFFER_SIZE];
    char *filename = "temp.html";

    // Receive URL from client
    memset(url, 0, sizeof(url));
    recv(client_socket, url, sizeof(url), 0);
    printf("[+] URL received: %s\n", url);

    // Fetch webpage using curl and store in temp file
    snprintf(command, sizeof(command), "curl -s -L \"%s\" -o %s", url, filename);
    system(command);

    // Send file contents to client
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        char *err = "Error: Failed to fetch page\n";
        send(client_socket, err, strlen(err), 0);
    } else {
        size_t bytes;
        while ((bytes = fread(buffer, 1, BUFFER_SIZE, fp)) > 0) {
            send(client_socket, buffer, bytes, 0);
        }
        fclose(fp);
    }

    close(client_socket);
    printf("[-] Connection closed.\n");
    return NULL;
}

int main() {
    int server_socket, client_socket, *new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    pthread_t tid;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket error");
        exit(1);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("[*] Proxy Server running on port %d...\n", PORT);

    // Accept multiple clients
    while (1) {
        addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("[+] Client connected.\n");

        new_sock = malloc(sizeof(int));
        *new_sock = client_socket;
        pthread_create(&tid, NULL, handle_client, new_sock);
        pthread_detach(tid);  // Automatically free thread resources
    }

    close(server_socket);
    return 0;
}
