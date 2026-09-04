#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->count = 0;
    }
    return instance;
}

void ConnectionPool_addConnection(int conn) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

int ConnectionPool_getConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return -1;
}

int main() {
    srand(time(0));
    int connections[] = {10, 20, 30, 40, 50};
    int n = sizeof(connections) / sizeof(connections[0]);

    for (int i = 0; i < n; i++) {
        ConnectionPool_addConnection(connections[i]);
    }

    for (int i = 0; i < n; i++) {
        int conn = ConnectionPool_getConnection();
        if (conn != -1) {
            printf("Connection %d retrieved\n", conn);
        } else {
            printf("No connections available\n");
        }
    }

    return 0;
}