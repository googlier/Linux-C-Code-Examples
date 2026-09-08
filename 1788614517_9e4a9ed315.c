#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* connectionPool;

ConnectionPool* createConnectionPool() {
    if (connectionPool != NULL) {
        return connectionPool;
    }
    connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    connectionPool->count = 0;
    return connectionPool;
}

int getConnection() {
    if (connectionPool->count >= MAX_CONNECTIONS) {
        return -1;
    }
    connectionPool->connections[connectionPool->count++] = rand() % 100;
    return connectionPool->connections[connectionPool->count - 1];
}

void releaseConnection(int connection) {
    int i;
    for (i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == connection) {
            connectionPool->connections[i] = connectionPool->connections[connectionPool->count - 1];
            connectionPool->count--;
            break;
        }
    }
}

void destroyConnectionPool() {
    if (connectionPool != NULL) {
        free(connectionPool);
        connectionPool = NULL;
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = createConnectionPool();
    for (int i = 0; i < 10; i++) {
        int connection = getConnection();
        if (connection != -1) {
            printf("Got connection: %d\n", connection);
        } else {
            printf("No more connections available\n");
        }
    }
    for (int i = 0; i < 5; i++) {
        int connection = rand() % 100;
        printf("Releasing connection: %d\n", connection);
        releaseConnection(connection);
    }
    destroyConnectionPool();
    return 0;
}