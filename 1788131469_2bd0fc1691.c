```c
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
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void addConnection(int conn) {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

void removeConnection(int conn) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            break;
        }
    }
}

void printConnections() {
    ConnectionPool* pool = getInstance();
    printf("Current connections: ");
    for (int i = 0; i < pool->count; i++) {
        printf("%d ", pool->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int conn = rand() % 100;
        addConnection(conn);
        printConnections();
        if (i % 2 == 0) {
            removeConnection(rand() % MAX_CONNECTIONS);
        }
    }

    return 0;
}
```