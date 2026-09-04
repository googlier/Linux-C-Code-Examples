#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = rand() % 100;
        return pool->connections[pool->count - 1];
    } else {
        return -1;
    }
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getInstance();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

// Problem: Implement a simple connection pool using the Singleton design pattern to manage up to 5 database connections.
// The program should allow getting and releasing connections.

int main() {
    srand(time(NULL));

    printf("Connection 1: %d\n", getConnection());
    printf("Connection 2: %d\n", getConnection());
    printf("Connection 3: %d\n", getConnection());
    printf("Connection 4: %d\n", getConnection());
    printf("Connection 5: %d\n", getConnection());
    printf("Connection 6: %d\n", getConnection()); // Should return -1 as pool is full

    releaseConnection(3);
    printf("Connection 7: %d\n", getConnection()); // Should return a new connection

    return 0;
}