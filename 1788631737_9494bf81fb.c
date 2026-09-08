#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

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

void addConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
    }
}

int getConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int ids[10];
    for (int i = 0; i < 10; i++) {
        ids[i] = rand() % 100;
        addConnection(ids[i]);
    }

    printf("Connection IDs:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", ids[i]);
    }
    printf("\n");

    printf("Searching for connection IDs:\n");
    for (int i = 0; i < 10; i++) {
        int index = getConnection(ids[i]);
        if (index != -1) {
            printf("ID %d found at index %d\n", ids[i], index);
        } else {
            printf("ID %d not found\n", ids[i]);
        }
    }

    return 0;
}