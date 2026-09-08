#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnectionPool;

DatabaseConnectionPool* getInstance() {
    static DatabaseConnectionPool instance;
    return &instance;
}

void connect() {
    DatabaseConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = rand() % 100;
        printf("Connection established. Total connections: %d\n", pool->count);
    } else {
        printf("Max connections reached.\n");
    }
}

void disconnect(int connectionId) {
    DatabaseConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connectionId) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            printf("Connection %d closed. Total connections: %d\n", connectionId, pool->count);
            return;
        }
    }
    printf("Connection %d not found.\n", connectionId);
}

int main() {
    srand(time(0));

    connect();
    connect();
    connect();
    connect();
    connect();

    disconnect(3);

    connect();

    return 0;
}