#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = { {0}, 0 };
    return &pool;
}

int allocateConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = 1;
        return 1;
    }
    return -1;
}

void freeConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count > 0) {
        pool->count--;
    }
}

int main() {
    srand(time(0));

    int connectionsNeeded = rand() % 11;

    for (int i = 0; i < connectionsNeeded; i++) {
        int result = allocateConnection();
        if (result == 1) {
            printf("Connection %d allocated\n", i + 1);
        } else {
            printf("Failed to allocate connection %d\n", i + 1);
        }
    }

    for (int i = 0; i < connectionsNeeded; i++) {
        freeConnection();
        printf("Connection %d freed\n", connectionsNeeded - i);
    }

    return 0;
}