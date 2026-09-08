#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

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

void connect(ConnectionPool* pool, int id) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
        printf("Connection established: %d\n", id);
    } else {
        printf("Connection pool is full\n");
    }
}

void disconnect(ConnectionPool* pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            printf("Connection closed: %d\n", id);
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(0));
    ConnectionPool* pool = getConnectionPool();

    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        connect(pool, id);
        disconnect(pool, id);
    }

    return 0;
}