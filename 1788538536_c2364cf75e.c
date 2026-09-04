#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* createConnectionManager() {
    ConnectionManager* manager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
    manager->count = 0;
    return manager;
}

int addConnection(ConnectionManager* manager, int id) {
    if (manager->count >= MAX_CONNECTIONS) return -1;
    manager->connections[manager->count++] = (Connection*)malloc(sizeof(Connection));
    manager->connections[manager->count - 1]->id = id;
    return 0;
}

void freeConnectionManager(ConnectionManager* manager) {
    for (int i = 0; i < manager->count; i++) {
        free(manager->connections[i]);
    }
    free(manager);
}

// Problem: Implement a simple connection manager that uses the Singleton design pattern to ensure only one instance of the connection manager exists.
// The manager should be able to add connections with unique IDs and free all resources when done.

int main() {
    srand(time(NULL));
    ConnectionManager* manager = createConnectionManager();

    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        if (addConnection(manager, id) == 0) {
            printf("Connection %d added successfully.\n", id);
        } else {
            printf("Failed to add connection %d.\n", id);
        }
    }

    freeConnectionManager(manager);

    return 0;
}