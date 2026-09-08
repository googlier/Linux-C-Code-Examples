#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connectionCount;
    int connections[MAX_CONNECTIONS];
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->connectionCount = 0;
    }
    return instance;
}

void connect(int connectionId) {
    ConnectionManager* manager = getInstance();
    if (manager->connectionCount < MAX_CONNECTIONS) {
        manager->connections[manager->connectionCount++] = connectionId;
        printf("Connection %d established\n", connectionId);
    } else {
        printf("Cannot establish connection, limit reached\n");
    }
}

void disconnect(int connectionId) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->connectionCount; i++) {
        if (manager->connections[i] == connectionId) {
            for (int j = i; j < manager->connectionCount - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->connectionCount--;
            printf("Connection %d disconnected\n", connectionId);
            return;
        }
    }
    printf("Connection %d not found\n", connectionId);
}

int main() {
    srand(time(NULL));
    int randomConnectionId = rand() % 100;

    connect(randomConnectionId);
    disconnect(randomConnectionId);

    return 0;
}