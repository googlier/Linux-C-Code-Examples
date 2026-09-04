#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* connectionPool;

ConnectionPool* getConnectionPool() {
    if (connectionPool == NULL) {
        connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        connectionPool->count = 0;
        srand(time(NULL));
    }
    return connectionPool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        printf("No available connections\n");
        return -1;
    }
    int connection = rand() % 100;
    pool->connections[pool->count++] = connection;
    return connection;
}

void freeConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    int conn1 = getConnection();
    printf("Got connection: %d\n", conn1);
    freeConnection(conn1);
    printf("Freed connection: %d\n", conn1);
    return 0;
}