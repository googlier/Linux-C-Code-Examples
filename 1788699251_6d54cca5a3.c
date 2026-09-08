#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool *createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->connections = (int *)malloc(MAX_CONNECTIONS * sizeof(int));
    pool->count = 0;
    return pool;
}

void destroyConnectionPool(ConnectionPool *pool) {
    free(pool->connections);
    free(pool);
}

int getConnection(ConnectionPool *pool) {
    if (pool->count >= MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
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
            return;
        }
    }
    printf("Connection not found in pool\n");
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = createConnectionPool();

    for (int i = 0; i < 10; i++) {
        int connection = getConnection(pool);
        if (connection != -1) {
            printf("Got connection: %d\n", connection);
            if (i % 3 == 0) {
                releaseConnection(pool, connection);
                printf("Released connection: %d\n", connection);
            }
        }
    }

    destroyConnectionPool(pool);
    return 0;
}