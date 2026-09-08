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
        pool->connections[pool->count] = pool->count + 1;
        return pool->count + 1;
    }
    return -1;
}

void releaseConnection(int conn) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = 0;
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int conn = getConnection();
    if (conn != -1) {
        printf("Connection %d acquired\n", conn);
        // Simulate some operations
        sleep(rand() % 5);
        releaseConnection(conn);
        printf("Connection %d released\n", conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}