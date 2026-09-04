#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_instance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManager_instance == NULL) {
        ConnectionManager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManager_instance->count = 0;
    }
    return ConnectionManager_instance;
}

int GetConnection() {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        return manager->connections[manager->count++];
    }
    return -1;
}

void ReleaseConnection(int connection) {
    ConnectionManager* manager = GetConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int connections[15];
    for (int i = 0; i < 15; i++) {
        connections[i] = GetConnection();
        if (connections[i] == -1) {
            printf("No more connections available\n");
            break;
        }
        printf("Got connection: %d\n", connections[i]);
    }
    for (int i = 0; i < 15; i++) {
        ReleaseConnection(connections[i]);
        printf("Released connection: %d\n", connections[i]);
    }
    return 0;
}