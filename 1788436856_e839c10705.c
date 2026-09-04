#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    instance.count = 0;
    return &instance;
}

int ConnectionManager_addConnection(int connId) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = connId;
        return 0;
    }
    return -1;
}

int ConnectionManager_removeConnection(int connId) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connId) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 0;
        }
    }
    return -1;
}

void ConnectionManager_displayConnections() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    printf("Active connections: ");
    for (int i = 0; i < manager->count; i++) {
        printf("%d ", manager->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int numConnections = rand() % 11; // Random number of connections between 0 and 10
    for (int i = 0; i < numConnections; i++) {
        int connId = rand() % 100; // Random connection ID between 0 and 99
        if (ConnectionManager_addConnection(connId) == 0) {
            printf("Added connection: %d\n", connId);
        } else {
            printf("Failed to add connection: %d\n", connId);
        }
    }
    ConnectionManager_displayConnections();
    for (int i = 0; i < numConnections / 2; i++) {
        int connId = rand() % 100; // Random connection ID between 0 and 99
        if (ConnectionManager_removeConnection(connId) == 0) {
            printf("Removed connection: %d\n", connId);
        } else {
            printf("Failed to remove connection: %d\n", connId);
        }
    }
    ConnectionManager_displayConnections();
    return 0;
}