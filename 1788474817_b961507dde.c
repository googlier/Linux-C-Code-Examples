#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = 0;
        }
        instance.count = 0;
    }
    return &instance;
}

int ConnectionManager_getConnection() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        return manager->connections[manager->count++];
    }
    return -1; // No more connections available
}

void ConnectionManager_releaseConnection(int connection) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = 0;
            manager->count--;
            break;
        }
    }
}

// Problem: Implement a simple HTTP GET request using the Singleton pattern for managing connections

int main() {
    int connection = ConnectionManager_getConnection();
    if (connection == -1) {
        printf("No connections available\n");
        return 1;
    }

    printf("Connection %d used\n", connection);

    // Simulate HTTP GET request
    printf("GET request sent on connection %d\n", connection);

    ConnectionManager_releaseConnection(connection);
    printf("Connection %d released\n", connection);

    return 0;
}