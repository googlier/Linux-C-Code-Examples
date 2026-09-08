#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool getInstance() {
    static ConnectionPool *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->count = 0;
    }
    return instance;
}

int getConnection(ConnectionPool *pool) {
    if (pool->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    Connection *newConnection = (Connection*)malloc(sizeof(Connection));
    newConnection->id = rand() % 100; // Simulate a connection ID
    pool->connections[pool->count++] = newConnection;
    return newConnection->id;
}

void freeConnection(ConnectionPool *pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i]->id == id) {
            free(pool->connections[i]);
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            break;
        }
    }
}

int main() {
    srand(time(0));
    ConnectionPool *pool = getInstance();
    int id = getConnection(pool);
    if (id != -1) {
        printf("Connection ID: %d\n", id);
        freeConnection(pool, id);
    } else {
        printf("No more connections available\n");
    }
    return 0;
}