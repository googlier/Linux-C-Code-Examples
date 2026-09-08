#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
    }
    return pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = pool->count;
        return pool->count - 1;
    } else {
        return -1;
    }
}

void releaseConnection(int connId) {
    ConnectionPool* pool = getConnectionPool();
    if (connId >= 0 && connId < pool->count) {
        pool->connections[--pool->count] = connId;
    }
}

int main() {
    srand(time(NULL));
    int connections[10];
    for (int i = 0; i < 10; i++) {
        int connId = getConnection();
        if (connId != -1) {
            connections[connId] = 1;
        } else {
            connections[i] = -1;
        }
    }

    for (int i = 0; i < 10; i++) {
        if (connections[i] != -1) {
            releaseConnection(i);
        }
    }

    return 0;
}