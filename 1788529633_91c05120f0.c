#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool *pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
        pool->connections = (int *)malloc(MAX_CONNECTIONS * sizeof(int));
        pool->count = 0;
    }
    return pool;
}

void addConnection(int conn) {
    ConnectionPool *pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
        printf("Connection %d added\n", conn);
    } else {
        printf("Connection pool full\n");
    }
}

void removeConnection(int conn) {
    ConnectionPool *pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            printf("Connection %d removed\n", conn);
            return;
        }
    }
    printf("Connection %d not found\n", conn);
}

void listConnections() {
    ConnectionPool *pool = getConnectionPool();
    printf("Current connections:\n");
    for (int i = 0; i < pool->count; i++) {
        printf("%d ", pool->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int conn = rand() % 100 + 1;
        addConnection(conn);
        listConnections();
        if (i % 2 == 0) {
            removeConnection(rand() % pool->count + 1);
        }
    }
    return 0;
}