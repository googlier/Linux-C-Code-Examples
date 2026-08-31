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

int ConnectionManager_addConnection(int id) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

int ConnectionManager_removeConnection(int id) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        if (ConnectionManager_addConnection(id)) {
            printf("Added connection: %d\n", id);
        } else {
            printf("Failed to add connection: %d\n", id);
        }
    }
    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        if (ConnectionManager_removeConnection(id)) {
            printf("Removed connection: %d\n", id);
        } else {
            printf("Failed to remove connection: %d\n", id);
        }
    }
    return 0;
}