#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_GetInstance() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

int ConnectionManager_GetConnection() {
    ConnectionManager* instance = ConnectionManager_GetInstance();
    if (instance->count < MAX_CONNECTIONS) {
        instance->connections[instance->count++] = rand() % 1000;
        return instance->connections[instance->count - 1];
    } else {
        return -1;
    }
}

void ConnectionManager_ReleaseConnection(int connection) {
    ConnectionManager* instance = ConnectionManager_GetInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == connection) {
            instance->connections[i] = instance->connections[--instance->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    int connections[5];
    for (int i = 0; i < 5; i++) {
        connections[i] = ConnectionManager_GetConnection();
        printf("Connection %d: %d\n", i + 1, connections[i]);
    }

    for (int i = 0; i < 5; i++) {
        ConnectionManager_ReleaseConnection(connections[i]);
    }

    return 0;
}