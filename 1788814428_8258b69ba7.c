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
    return &instance;
}

void ConnectionPool_init() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    pool->count = 0;
}

int ConnectionPool_getConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    }
    return -1; // No more connections available
}

void ConnectionPool_releaseConnection(int connection) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    ConnectionPool_init();

    for (int i = 0; i < 15; i++) {
        int connection = ConnectionPool_getConnection();
        if (connection != -1) {
            printf("Connection %d acquired\n", connection);
            if (i % 3 == 0) {
                ConnectionPool_releaseConnection(connection);
                printf("Connection %d released\n", connection);
            }
        } else {
            printf("No more connections available\n");
        }
    }

    return 0;
}