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

void useConnection(int connection) {
    printf("Using connection: %d\n", connection);
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = getConnectionPool();
    useConnection(pool->connections[0]);
    return 0;
}