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
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        if (pool != NULL) {
            pool->count = 0;
        }
    }
    return pool;
}

void addConnection(int conn) {
    ConnectionPool* pool = getConnectionPool();
    if (pool != NULL && pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool != NULL && pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        int conn = rand() % 100;
        addConnection(conn);
        printf("Added connection: %d\n", conn);
    }
    printf("\n");
    for (int i = 0; i < 20; i++) {
        int conn = getConnection();
        printf("Got connection: %d\n", conn);
    }
    return 0;
}