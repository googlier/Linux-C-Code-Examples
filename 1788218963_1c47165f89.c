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
    static ConnectionPool pool = {0};
    if (pool.count < MAX_CONNECTIONS) {
        pool.connections[pool.count++] = rand() % 100;
        return &pool;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = getConnectionPool();
    if (pool != NULL) {
        printf("Connection allocated: %d\n", pool->connections[pool->count - 1]);
    } else {
        printf("No more connections available\n");
    }
    return 0;
}