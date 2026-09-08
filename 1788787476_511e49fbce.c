#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

void acquireConnection(int id) {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
        printf("Connection %d acquired\n", id);
    } else {
        printf("No more connections available\n");
    }
}

void releaseConnection(int id) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            printf("Connection %d released\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        acquireConnection(rand() % 100);
        if (rand() % 2 == 0) {
            releaseConnection(rand() % 100);
        }
    }
    return 0;
}