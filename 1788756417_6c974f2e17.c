#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (pool->connections[i] == 0) {
            pool->connections[i] = 1;
            return i + 1;
        }
    }
    return -1;
}

void releaseConnection(int connectionId) {
    ConnectionPool* pool = getConnectionPool();
    if (connectionId > 0 && connectionId <= MAX_CONNECTIONS) {
        pool->connections[connectionId - 1] = 0;
    }
}

int main() {
    srand(time(NULL));
    int connections[10];
    for (int i = 0; i < 10; i++) {
        connections[i] = getConnection();
        printf("Got connection %d\n", connections[i]);
    }

    for (int i = 0; i < 10; i++) {
        releaseConnection(connections[i]);
        printf("Released connection %d\n", connections[i]);
    }

    return 0;
}