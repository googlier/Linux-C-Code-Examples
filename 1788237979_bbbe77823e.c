#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} Server;

Server* get_server_instance() {
    static Server instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int add_connection(int socket) {
    Server* server = get_server_instance();
    if (server->count >= MAX_CONNECTIONS) {
        return -1; // Connection limit reached
    }
    server->connections[server->count++] = socket;
    return 0;
}

void remove_connection(int socket) {
    Server* server = get_server_instance();
    for (int i = 0; i < server->count; i++) {
        if (server->connections[i] == socket) {
            server->connections[i] = server->connections[server->count - 1];
            server->count--;
            break;
        }
    }
}

int main() {
    Server* server = get_server_instance();
    printf("Server instance created\n");

    int connection1 = 123;
    int connection2 = 456;
    if (add_connection(connection1) == 0) {
        printf("Connection %d added\n", connection1);
    }
    if (add_connection(connection2) == 0) {
        printf("Connection %d added\n", connection2);
    }

    remove_connection(connection1);
    printf("Connection %d removed\n", connection1);

    return 0;
}