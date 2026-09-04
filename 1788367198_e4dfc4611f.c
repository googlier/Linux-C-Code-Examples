#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    return &instance;
}

void connect(ConnectionPool* pool, int connectionId) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connectionId;
        printf("Connection %d established\n", connectionId);
    } else {
        printf("Connection pool is full\n");
    }
}

void disconnect(ConnectionPool* pool, int connectionId) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connectionId) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            printf("Connection %d disconnected\n", connectionId);
            return;
        }
    }
    printf("Connection %d not found\n", connectionId);
}

int main() {
    srand(time(0));

    ConnectionPool* pool = getInstance();

    int connections[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int i = 0; i < 10; i++) {
        connect(pool, connections[i]);
    }

    disconnect(pool, 3);
    disconnect(pool, 6);
    disconnect(pool, 11);

    return 0;
}