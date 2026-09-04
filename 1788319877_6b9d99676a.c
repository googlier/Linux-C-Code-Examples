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
    static ConnectionPool pool;
    static int initialized = 0;

    if (!initialized) {
        pool.count = 0;
        initialized = 1;
    }

    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

// Problem: Implement a program that manages a pool of database connections using the Singleton design pattern.

int main() {
    srand(time(0));

    // Simulate database operations
    for (int i = 0; i < 20; i++) {
        int connection = getConnection();
        if (connection == -1) {
            printf("No available connections\n");
        } else {
            printf("Using connection %d\n", connection);
            // Simulate database operation
            releaseConnection(connection);
        }
    }

    return 0;
}