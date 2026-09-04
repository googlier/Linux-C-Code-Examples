#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int lastConnection;
} ConnectionManager;

ConnectionManager *connectionManager = NULL;

ConnectionManager* getConnectionManager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connectionManager->count = 0;
        connectionManager->lastConnection = -1;
    }
    return connectionManager;
}

void connect(int id) {
    if (connectionManager->count < MAX_CONNECTIONS) {
        connectionManager->connections[connectionManager->count++] = id;
        connectionManager->lastConnection = id;
        printf("Connected: %d\n", id);
    } else {
        printf("Max connections reached\n");
    }
}

void disconnect(int id) {
    for (int i = 0; i < connectionManager->count; i++) {
        if (connectionManager->connections[i] == id) {
            for (int j = i; j < connectionManager->count - 1; j++) {
                connectionManager->connections[j] = connectionManager->connections[j + 1];
            }
            connectionManager->count--;
            if (connectionManager->lastConnection == id) {
                connectionManager->lastConnection = -1;
            }
            printf("Disconnected: %d\n", id);
            return;
        }
    }
    printf("Connection not found: %d\n", id);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        if (rand() % 2 == 0) {
            connect(id);
        } else {
            disconnect(id);
        }
    }
    free(connectionManager);
    return 0;
}