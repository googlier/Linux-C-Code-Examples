#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int *connections;
    int count;
    int max;
} ConnectionManager;

ConnectionManager *ConnectionManager_instance = NULL;

ConnectionManager* ConnectionManager_getInstance() {
    if (ConnectionManager_instance == NULL) {
        ConnectionManager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManager_instance->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        ConnectionManager_instance->count = 0;
        ConnectionManager_instance->max = MAX_CONNECTIONS;
    }
    return ConnectionManager_instance;
}

void ConnectionManager_addConnection(int id) {
    ConnectionManager *instance = ConnectionManager_getInstance();
    if (instance->count < instance->max) {
        instance->connections[instance->count] = id;
        instance->count++;
    }
}

void ConnectionManager_removeConnection(int id) {
    ConnectionManager *instance = ConnectionManager_getInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == id) {
            for (int j = i; j < instance->count - 1; j++) {
                instance->connections[j] = instance->connections[j + 1];
            }
            instance->count--;
            return;
        }
    }
}

void ConnectionManager_printConnections() {
    ConnectionManager *instance = ConnectionManager_getInstance();
    printf("Connections: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int id;

    for (int i = 0; i < 15; i++) {
        id = rand() % 20;
        if (i % 2 == 0) {
            ConnectionManager_addConnection(id);
        } else {
            ConnectionManager_removeConnection(id);
        }
    }

    ConnectionManager_printConnections();

    return 0;
}