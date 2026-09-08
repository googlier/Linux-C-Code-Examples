#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* connectionManager = NULL;

ConnectionManager* getConnectionManager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connectionManager->count = 0;
    }
    return connectionManager;
}

int addConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 0;
    }
    return -1;
}

int main() {
    srand(time(0));
    int num_connections = rand() % 20 + 1;

    for (int i = 0; i < num_connections; i++) {
        int id = rand() % 100;
        if (addConnection(id) != 0) {
            printf("Failed to add connection %d\n", id);
        } else {
            printf("Added connection %d\n", id);
        }
    }

    ConnectionManager* manager = getConnectionManager();
    printf("Total connections: %d\n", manager->count);

    for (int i = 0; i < manager->count; i++) {
        printf("Connection %d: %d\n", i, manager->connections[i]);
    }

    free(manager);
    return 0;
}