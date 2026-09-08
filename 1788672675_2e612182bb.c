#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.connection_count = 0;
        initialized = 1;
    }

    return &instance;
}

int ConnectionManager_addConnection() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->connection_count < MAX_CONNECTIONS) {
        manager->connection_count++;
        return 1;
    }
    return 0;
}

int ConnectionManager_removeConnection() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->connection_count > 0) {
        manager->connection_count--;
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int connections = 0;
    int total_connections = 10;

    for (int i = 0; i < total_connections; i++) {
        if (rand() % 2 == 0) {
            if (ConnectionManager_addConnection()) {
                connections++;
                printf("Connection added. Total connections: %d\n", connections);
            } else {
                printf("Cannot add connection. Max limit reached.\n");
            }
        } else {
            if (ConnectionManager_removeConnection()) {
                connections--;
                printf("Connection removed. Total connections: %d\n", connections);
            } else {
                printf("Cannot remove connection. No connections to remove.\n");
            }
        }
    }

    return 0;
}