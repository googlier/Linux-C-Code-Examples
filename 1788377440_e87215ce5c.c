#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* poolInstance = NULL;

ConnectionPool* getConnectionPool() {
    if (poolInstance == NULL) {
        poolInstance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        poolInstance->count = 0;
    }
    return poolInstance;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    } else {
        printf("No available connections\n");
        return -1;
    }
}

void freeConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(0));
    int connections[15];
    for (int i = 0; i < 15; i++) {
        connections[i] = getConnection();
    }
    for (int i = 0; i < 15; i++) {
        freeConnection(connections[i]);
    }
    return 0;
}