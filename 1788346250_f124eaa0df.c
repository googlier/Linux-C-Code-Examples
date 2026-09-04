#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void ConnectionPool_addConnection(int connection) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connection;
    }
}

int ConnectionPool_removeConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return -1;
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        ConnectionPool_addConnection(rand() % 100);
    }
    for (int i = 0; i < 5; i++) {
        printf("Connection removed: %d\n", ConnectionPool_removeConnection());
    }
    return 0;
}