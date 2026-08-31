#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
} Connection;

typedef struct ConnectionPool {
    Connection* connections[MAX_CONNECTIONS];
    int size;
} ConnectionPool;

Connection* getConnection(ConnectionPool* pool) {
    if (pool->size == 0) {
        printf("No available connections\n");
        return NULL;
    }
    Connection* connection = pool->connections[--pool->size];
    return connection;
}

void releaseConnection(ConnectionPool* pool, Connection* connection) {
    if (pool->size == MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
        return;
    }
    pool->connections[pool->size++] = connection;
}

ConnectionPool* createConnectionPool() {
    ConnectionPool* pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->size = 0;
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        pool->connections[i] = (Connection*)malloc(sizeof(Connection));
        pool->connections[i]->id = i + 1;
    }
    return pool;
}

void destroyConnectionPool(ConnectionPool* pool) {
    for (int i = 0; i < pool->size; i++) {
        free(pool->connections[i]);
    }
    free(pool);
}

// Problem: Implement a simple connection pool using the Singleton design pattern

int main() {
    srand(time(NULL));
    ConnectionPool* pool = createConnectionPool();
    
    Connection* conn = getConnection(pool);
    if (conn != NULL) {
        printf("Got connection: %d\n", conn->id);
        releaseConnection(pool, conn);
    }
    
    destroyConnectionPool(pool);
    return 0;
}