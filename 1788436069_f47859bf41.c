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
    if (pool.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = i;
        }
        pool.count = MAX_CONNECTIONS;
    }
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count > 0) {
        int connection = pool->connections[--pool->count];
        printf("Connection %d retrieved\n", connection);
        return connection;
    }
    printf("No more connections available\n");
    return -1;
}

void returnConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connection;
        printf("Connection %d returned\n", connection);
    } else {
        printf("Connection pool is full, cannot return connection %d\n", connection);
    }
}

// Problem: Simulate a simple connection pool for a database

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        if (rand() % 2 == 0) {
            getConnection();
        } else {
            returnConnection(rand() % MAX_CONNECTIONS);
        }
    }
    return 0;
}