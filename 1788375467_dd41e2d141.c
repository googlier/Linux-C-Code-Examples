#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int *connections;
    int connection_count;
} Server;

Server* get_server_instance() {
    static Server *instance = NULL;
    if (instance == NULL) {
        instance = (Server *)malloc(sizeof(Server));
        instance->id = rand() % 1000;
        instance->connections = (int *)malloc(MAX_CONNECTIONS * sizeof(int));
        instance->connection_count = 0;
        srand(time(NULL));
    }
    return instance;
}

void connect_to_server(int connection_id) {
    Server *server = get_server_instance();
    if (server->connection_count < MAX_CONNECTIONS) {
        server->connections[server->connection_count++] = connection_id;
        printf("Connected to server %d\n", server->id);
    } else {
        printf("Server %d is full\n", server->id);
    }
}

void disconnect_from_server(int connection_id) {
    Server *server = get_server_instance();
    for (int i = 0; i < server->connection_count; i++) {
        if (server->connections[i] == connection_id) {
            for (int j = i; j < server->connection_count - 1; j++) {
                server->connections[j] = server->connections[j + 1];
            }
            server->connection_count--;
            printf("Disconnected from server %d\n", server->id);
            return;
        }
    }
    printf("Connection %d not found\n", connection_id);
}

int main() {
    connect_to_server(1);
    connect_to_server(2);
    connect_to_server(3);
    connect_to_server(4);
    connect_to_server(5);
    connect_to_server(6);
    disconnect_from_server(2);
    return 0;
}