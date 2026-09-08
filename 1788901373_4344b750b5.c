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

ConnectionManager* getInstance() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connectionManager->count = 0;
    }
    return connectionManager;
}

int getConnection() {
    if (getInstance()->count >= MAX_CONNECTIONS) {
        return -1;
    }
    return getInstance()->connections[getInstance()->count++];
}

void releaseConnection(int connectionId) {
    int i;
    for (i = 0; i < getInstance()->count; i++) {
        if (getInstance()->connections[i] == connectionId) {
            getInstance()->connections[i] = getInstance()->connections[getInstance()->count - 1];
            getInstance()->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int i, connection;

    for (i = 0; i < 150; i++) {
        connection = getConnection();
        if (connection == -1) {
            printf("No available connections\n");
        } else {
            printf("Connection %d acquired\n", connection);
        }
        if (i % 5 == 0 && i > 0) {
            releaseConnection(i % 5);
            printf("Connection %d released\n", i % 5);
        }
    }

    return 0;
}