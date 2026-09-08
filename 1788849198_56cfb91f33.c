#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool *connectionPool = NULL;

ConnectionPool* getConnectionPool() {
    if (connectionPool == NULL) {
        connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        connectionPool->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        connectionPool->count = 0;
    }
    return connectionPool;
}

int getConnection() {
    if (connectionPool->count >= MAX_CONNECTIONS) {
        printf("No available connections\n");
        return -1;
    }
    return connectionPool->connections[connectionPool->count++];
}

void releaseConnection(int connection) {
    int i;
    for (i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == connection) {
            connectionPool->connections[i] = connectionPool->connections[--connectionPool->count];
            break;
        }
    }
}

// Problem: Implement a simple TCP client using a singleton connection pool

int main() {
    srand(time(NULL));
    ConnectionPool *pool = getConnectionPool();

    int conn1 = getConnection();
    if (conn1 != -1) {
        printf("Connection %d acquired\n", conn1);
    }

    int conn2 = getConnection();
    if (conn2 != -1) {
        printf("Connection %d acquired\n", conn2);
    }

    releaseConnection(conn1);
    printf("Connection %d released\n", conn1);

    int conn3 = getConnection();
    if (conn3 != -1) {
        printf("Connection %d acquired\n", conn3);
    }

    return 0;
}