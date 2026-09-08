#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool instance;
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    pool->connections[pool->count++] = rand() % 100; // Simulate connection id
    return pool->connections[pool->count - 1];
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int connection = getConnection();
    if (connection != -1) {
        printf("Connection %d acquired\n", connection);
        releaseConnection(connection);
        printf("Connection %d released\n", connection);
    } else {
        printf("No more connections available\n");
    }
    return 0;
}