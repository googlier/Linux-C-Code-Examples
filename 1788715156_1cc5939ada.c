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
    } else {
        printf("No available connections\n");
        return -1;
    }
}

void releaseConnection(int conn) {
    ConnectionPool* pool = getConnectionPool();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
    if (i == pool->count) {
        printf("Connection not found\n");
    }
}

int main() {
    srand(time(NULL));
    int conn1 = getConnection();
    printf("Connection 1: %d\n", conn1);
    int conn2 = getConnection();
    printf("Connection 2: %d\n", conn2);
    releaseConnection(conn1);
    printf("Released Connection 1\n");
    int conn3 = getConnection();
    printf("Connection 3: %d\n", conn3);
    return 0;
}