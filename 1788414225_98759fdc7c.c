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
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = 1;
        return pool->count;
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    if (id > 0 && id <= pool->count) {
        pool->connections[id - 1] = 0;
    }
}

int main() {
    srand(time(0));
    int connections[MAX_CONNECTIONS];
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = getConnection();
    }

    printf("Connections: ");
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        printf("%d ", connections[i]);
    }
    printf("\n");

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] != -1) {
            releaseConnection(connections[i]);
        }
    }

    return 0;
}