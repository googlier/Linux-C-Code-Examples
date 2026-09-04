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

int ConnectionManager_getConnection() {
    ConnectionManager* instance = ConnectionManager_getInstance();
    if (instance->count < MAX_CONNECTIONS) {
        instance->connections[instance->count] = rand() % 100;
        return instance->connections[instance->count++];
    } else {
        return -1; // Max connections reached
    }
}

void ConnectionManager_releaseConnection(int connection) {
    ConnectionManager* instance = ConnectionManager_getInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == connection) {
            for (int j = i; j < instance->count - 1; j++) {
                instance->connections[j] = instance->connections[j + 1];
            }
            instance->count--;
            return;
        }
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        int connection = ConnectionManager_getConnection();
        if (connection != -1) {
            printf("Got connection: %d\n", connection);
        } else {
            printf("Failed to get connection: Max connections reached\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        ConnectionManager_releaseConnection(rand() % 100);
    }

    return 0;
}