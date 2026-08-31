#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int* connections;
    int count;
    int size;
} ConnectionPool;

ConnectionPool* ConnectionPool_create() {
    ConnectionPool* pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
    pool->count = 0;
    pool->size = MAX_CONNECTIONS;
    return pool;
}

void ConnectionPool_destroy(ConnectionPool* pool) {
    free(pool->connections);
    free(pool);
}

int ConnectionPool_getConnection(ConnectionPool* pool) {
    if (pool->count < pool->size) {
        return pool->connections[pool->count++];
    }
    return -1; // No available connections
}

void ConnectionPool_releaseConnection(ConnectionPool* pool, int connection) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = ConnectionPool_create();

    for (int i = 0; i < 10; i++) {
        int connection = ConnectionPool_getConnection(pool);
        if (connection != -1) {
            printf("Got connection: %d\n", connection);
            // Simulate some work with the connection
            sleep(rand() % 2);
            ConnectionPool_releaseConnection(pool, connection);
        } else {
            printf("No available connections\n");
        }
    }

    ConnectionPool_destroy(pool);
    return 0;
}