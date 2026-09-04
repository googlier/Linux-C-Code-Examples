#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool instance = {0};
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    } else {
        return -1; // No more connections available
    }
}

void releaseConnection(int connectionId) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connectionId) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int connectionIds[5];
    for (int i = 0; i < 5; i++) {
        connectionIds[i] = getConnection();
        if (connectionIds[i] != -1) {
            printf("Connection %d acquired\n", connectionIds[i]);
        } else {
            printf("No more connections available\n");
            break;
        }
    }

    for (int i = 0; i < 5; i++) {
        releaseConnection(connectionIds[i]);
        printf("Connection %d released\n", connectionIds[i]);
    }

    return 0;
}