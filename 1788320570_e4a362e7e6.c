#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        instance->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        instance->count = 0;
    }
    return instance;
}

int getConnection() {
    ConnectionPool *pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        return -1;
    }
    pool->connections[pool->count++] = 1;
    return pool->count;
}

void releaseConnection(int connId) {
    ConnectionPool *pool = getConnectionPool();
    if (connId > 0 && connId <= pool->count) {
        pool->connections[connId-1] = 0;
        pool->count--;
    }
}

// Problem: Implement a simple random number generator using the Singleton Design Pattern and C code.

int main() {
    srand(time(NULL));
    int numConnections = getConnection();
    if (numConnections == -1) {
        printf("No available connections\n");
        return 1;
    }
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
    releaseConnection(numConnections);
    return 0;
}