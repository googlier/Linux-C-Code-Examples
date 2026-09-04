#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int initialized;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (!pool.initialized) {
        pool.count = 0;
        pool.initialized = 1;
    }
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    int connection = rand() % 100; // Simulating a connection
    pool->connections[pool->count++] = connection;
    return connection;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int connection = getConnection();
    if (connection != -1) {
        printf("Connection established: %d\n", connection);
        releaseConnection(connection);
        printf("Connection released: %d\n", connection);
    } else {
        printf("No more connections available\n");
    }
    return 0;
}