#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (pool.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = rand() % 1000;
        }
        pool.count = MAX_CONNECTIONS;
    }
    return &pool;
}

int main() {
    ConnectionPool* pool = getConnectionPool();
    printf("Random Connection ID: %d\n", pool->connections[rand() % pool->count]);
    return 0;
}