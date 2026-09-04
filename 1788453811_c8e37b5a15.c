#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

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

int getConnection() {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = 1;
        return 1;
    }
    return 0;
}

void releaseConnection() {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count > 0) {
        manager->connections[--manager->count] = 0;
    }
}

// Problem: Implement a function to simulate a simple database connection system
// The system should support up to MAX_CONNECTIONS concurrent connections
// and use a Singleton pattern for managing these connections

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        if (getConnection()) {
            printf("Connection %d established\n", i+1);
        } else {
            printf("Connection %d failed\n", i+1);
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        releaseConnection();
        printf("Connection %d released\n", i+1);
    }

    return 0;
}