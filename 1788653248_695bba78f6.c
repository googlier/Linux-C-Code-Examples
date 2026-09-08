#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
    int capacity;
} ConnectionPool;

ConnectionPool* createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
    pool->count = 0;
    pool->capacity = MAX_CONNECTIONS;
    return pool;
}

void destroyConnectionPool(ConnectionPool *pool) {
    free(pool->connections);
    free(pool);
}

int getConnection(ConnectionPool *pool) {
    if (pool->count == pool->capacity) {
        printf("No available connections\n");
        return -1;
    }
    int connection = rand() % 100;
    pool->connections[pool->count++] = connection;
    return connection;
}

void releaseConnection(ConnectionPool *pool, int connection) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

int main() {
    srand(time(0));
    ConnectionPool *pool = createConnectionPool();
    
    int connection = getConnection(pool);
    if (connection != -1) {
        printf("Got connection: %d\n", connection);
        releaseConnection(pool, connection);
        printf("Released connection: %d\n", connection);
    }
    
    destroyConnectionPool(pool);
    return 0;
}