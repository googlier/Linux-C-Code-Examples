#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* createConnectionPool() {
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
        srand(time(NULL));
    }
    return pool;
}

int getConnection(ConnectionPool* pool) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = rand() % 100;
        return pool->connections[pool->count++];
    }
    return -1;
}

void releaseConnection(ConnectionPool* pool, int connection) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
}

int main() {
    ConnectionPool* pool = createConnectionPool();
    int connection = getConnection(pool);
    if (connection != -1) {
        printf("Connection %d acquired\n", connection);
        releaseConnection(pool, connection);
        printf("Connection %d released\n", connection);
    } else {
        printf("No available connections\n");
    }
    return 0;
}