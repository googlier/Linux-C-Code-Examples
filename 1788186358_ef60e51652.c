#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*addConnection)(struct ConnectionPool*, int);
    int (*removeConnection)(struct ConnectionPool*, int);
} ConnectionPool;

int addConnection(ConnectionPool *pool, int conn) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
        return 0;
    }
    return -1;
}

int removeConnection(ConnectionPool *pool, int conn) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            return 0;
        }
    }
    return -1;
}

ConnectionPool *createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->count = 0;
    pool->addConnection = addConnection;
    pool->removeConnection = removeConnection;
    return pool;
}

void destroyConnectionPool(ConnectionPool *pool) {
    free(pool);
}

int main() {
    srand(time(0));
    ConnectionPool *pool = createConnectionPool();
    
    for (int i = 0; i < 15; i++) {
        int conn = rand() % 100;
        if (pool->addConnection(pool, conn) == 0) {
            printf("Added connection: %d\n", conn);
        } else {
            printf("Connection pool full, cannot add: %d\n", conn);
        }
    }
    
    for (int i = 0; i < 10; i++) {
        int conn = rand() % 100;
        if (pool->removeConnection(pool, conn) == 0) {
            printf("Removed connection: %d\n", conn);
        } else {
            printf("Connection not found: %d\n", conn);
        }
    }
    
    destroyConnectionPool(pool);
    return 0;
}