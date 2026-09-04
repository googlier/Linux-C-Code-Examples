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
    if (pool.count < MAX_CONNECTIONS) {
        pool.connections[pool.count++] = rand() % 100;
    }
    return &pool;
}

// Problem: Implement a function to find the average of all connections in the pool

int main() {
    srand(time(NULL));
    ConnectionPool* pool = getConnectionPool();
    int total = 0;
    for (int i = 0; i < pool->count; i++) {
        total += pool->connections[i];
    }
    if (pool->count > 0) {
        printf("Average connection value: %f\n", (float)total / pool->count);
    } else {
        printf("No connections available.\n");
    }
    return 0;
}