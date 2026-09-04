#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *ConnectionManagerInstance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManagerInstance == NULL) {
        ConnectionManagerInstance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManagerInstance->count = 0;
    }
    return ConnectionManagerInstance;
}

void Connect(int id) {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("Max connections reached\n");
    }
}

void Disconnect(int id) {
    ConnectionManager* manager = GetConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        Connect(ids[i]);
        if (rand() % 2 == 0) {
            Disconnect(ids[i]);
        }
    }

    return 0;
}