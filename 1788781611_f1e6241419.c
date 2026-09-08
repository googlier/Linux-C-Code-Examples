#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_GetInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void ConnectionPool_AddConnection(int connId) {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connId;
    } else {
        printf("Connection pool is full\n");
    }
}

int ConnectionPool_GetConnection() {
    ConnectionPool* pool = ConnectionPool_GetInstance();
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    } else {
        printf("No connections available\n");
        return -1;
    }
}

// Problem: Implement a simple connection pool using the Singleton design pattern
// to manage a limited number of database connections

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        int connId = rand() % 100;
        ConnectionPool_AddConnection(connId);
        printf("Added connection %d\n", connId);
    }

    for (int i = 0; i < 10; i++) {
        int connId = ConnectionPool_GetConnection();
        printf("Got connection %d\n", connId);
    }

    return 0;
}