#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_instance = NULL;

ConnectionManager* ConnectionManager_getInstance() {
    if (ConnectionManager_instance == NULL) {
        ConnectionManager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManager_instance->count = 0;
    }
    return ConnectionManager_instance;
}

void ConnectionManager_addConnection(int connection) {
    ConnectionManager* instance = ConnectionManager_getInstance();
    if (instance->count < MAX_CONNECTIONS) {
        instance->connections[instance->count++] = connection;
    }
}

int ConnectionManager_getConnectionCount() {
    ConnectionManager* instance = ConnectionManager_getInstance();
    return instance->count;
}

void ConnectionManager_releaseInstance() {
    free(ConnectionManager_instance);
    ConnectionManager_instance = NULL;
}

int main() {
    srand(time(NULL));

    int randomConnections = rand() % (MAX_CONNECTIONS + 1);
    for (int i = 0; i < randomConnections; i++) {
        ConnectionManager_addConnection(rand() % 100);
    }

    printf("Number of connections: %d\n", ConnectionManager_getConnectionCount());

    ConnectionManager_releaseInstance();

    return 0;
}