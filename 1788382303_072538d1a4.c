#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnectionPool;

DatabaseConnectionPool* getDatabaseConnectionPool() {
    static DatabaseConnectionPool instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = rand() % 1000;
        }
        instance.count = MAX_CONNECTIONS;
    }
    return &instance;
}

// Problem: Implement a function to find the maximum number of connections in the pool

int findMaxConnections() {
    DatabaseConnectionPool* pool = getDatabaseConnectionPool();
    int max = pool->connections[0];
    for (int i = 1; i < pool->count; i++) {
        if (pool->connections[i] > max) {
            max = pool->connections[i];
        }
    }
    return max;
}

int main() {
    printf("Maximum Connections: %d\n", findMaxConnections());
    return 0;
}