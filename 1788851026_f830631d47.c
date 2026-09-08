#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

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

int connect(int id) {
    if (getConnectionManager()->count < MAX_CONNECTIONS) {
        getConnectionManager()->connections[getConnectionManager()->count] = id;
        getConnectionManager()->count++;
        return 1;
    }
    return 0;
}

void disconnect(int id) {
    for (int i = 0; i < getConnectionManager()->count; i++) {
        if (getConnectionManager()->connections[i] == id) {
            for (int j = i; j < getConnectionManager()->count - 1; j++) {
                getConnectionManager()->connections[j] = getConnectionManager()->connections[j + 1];
            }
            getConnectionManager()->count--;
            return;
        }
    }
}

int checkConnection(int id) {
    for (int i = 0; i < getConnectionManager()->count; i++) {
        if (getConnectionManager()->connections[i] == id) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int id = rand() % 100;

    if (connect(id)) {
        printf("Connected with ID: %d\n", id);
    } else {
        printf("Failed to connect with ID: %d\n", id);
    }

    if (checkConnection(id)) {
        printf("Connection with ID: %d is active\n", id);
    } else {
        printf("No connection with ID: %d\n", id);
    }

    disconnect(id);

    if (checkConnection(id)) {
        printf("Connection with ID: %d is active\n", id);
    } else {
        printf("No connection with ID: %d\n", id);
    }

    return 0;
}