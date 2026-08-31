```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* createConnectionPool() {
    ConnectionPool* pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->count = 0;
    return pool;
}

int getConnection(ConnectionPool* pool) {
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    } else {
        return -1; // No available connections
    }
}

void releaseConnection(ConnectionPool* pool, int connection) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

void destroyConnectionPool(ConnectionPool* pool) {
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = createConnectionPool();

    for (int i = 0; i < 15; i++) {
        int conn = getConnection(pool);
        if (conn == -1) {
            printf("No available connections\n");
        } else {
            printf("Connection %d acquired\n", conn);
            releaseConnection(pool, conn);
        }
    }

    destroyConnectionPool(pool);
    return 0;
}
```