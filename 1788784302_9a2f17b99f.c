#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerInstance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManagerInstance == NULL) {
        ConnectionManagerInstance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManagerInstance->count = 0;
    }
    return ConnectionManagerInstance;
}

int GetConnection() {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = 1;
        return 1;
    }
    return 0;
}

void ReleaseConnection() {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count > 0) {
        manager->connections[--manager->count] = 0;
    }
}

// Problem: Implement a function to simulate the behavior of a connection pool using the Singleton design pattern.
// The function should get and release connections from the pool.

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        if (GetConnection()) {
            printf("Connection %d acquired\n", i + 1);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        ReleaseConnection();
        printf("Connection %d released\n", i + 1);
    }

    for (int i = 0; i < 5; i++) {
        if (GetConnection()) {
            printf("Connection %d acquired\n", i + 1);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}