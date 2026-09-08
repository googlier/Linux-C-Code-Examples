#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
    int is_active;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int current_connections;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->current_connections = 0;
    }
    return instance;
}

int get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->current_connections >= MAX_CONNECTIONS) {
        return -1;
    }
    manager->connections[manager->current_connections].connection_id = manager->current_connections + 1;
    manager->connections[manager->current_connections].is_active = 1;
    manager->current_connections++;
    return manager->connections[manager->current_connections - 1].connection_id;
}

void release_connection(int connection_id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->current_connections; i++) {
        if (manager->connections[i].connection_id == connection_id) {
            manager->connections[i].is_active = 0;
            break;
        }
    }
}

// Problem: Implement a simple program that simulates a connection manager using the Singleton Design Pattern.
// The program should have functions to get a connection and release a connection.
// The maximum number of connections is defined by MAX_CONNECTIONS.
// If all connections are in use, get_connection should return -1.

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int connection_id = get_connection();
        if (connection_id == -1) {
            printf("No available connections\n");
        } else {
            printf("Connection %d acquired\n", connection_id);
            if (rand() % 2 == 0) {
                release_connection(connection_id);
                printf("Connection %d released\n", connection_id);
            }
        }
    }

    return 0;
}