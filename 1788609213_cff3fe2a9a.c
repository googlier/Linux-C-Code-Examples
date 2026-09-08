#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int ConnectionPool_getConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    }
    return -1;
}

void ConnectionPool_releaseConnection(int connection) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

// Problem: Implement a simple connection pool for managing database connections
// Solution: Use the Singleton design pattern to ensure only one instance of the connection pool exists

int main() {
    srand(time(NULL));
    int connections[15];
    for (int i = 0; i < 15; i++) {
        connections[i] = ConnectionPool_getConnection();
        if (connections[i] == -1) {
            printf("Connection pool is full\n");
        } else {
            printf("Got connection %d\n", connections[i]);
        }
    }
    for (int i = 0; i < 15; i++) {
        ConnectionPool_releaseConnection(connections[i]);
        printf("Released connection %d\n", connections[i]);
    }
    return 0;
}