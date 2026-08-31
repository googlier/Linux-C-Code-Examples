#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void ConnectionPool_acquire(ConnectionPool* pool, int connectionId) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connectionId;
    } else {
        printf("Connection pool is full\n");
    }
}

void ConnectionPool_release(ConnectionPool* pool, int connectionId) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connectionId) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = ConnectionPool_getInstance();

    int connectionId = rand() % 100;

    printf("Acquiring connection %d\n", connectionId);
    ConnectionPool_acquire(pool, connectionId);

    printf("Releasing connection %d\n", connectionId);
    ConnectionPool_release(pool, connectionId);

    return 0;
}