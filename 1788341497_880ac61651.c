#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
    }
    return pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = rand() % 100;
        return pool->connections[pool->count - 1];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

int main() {
    srand(time(0));
    int connection = getConnection();
    if (connection != -1) {
        printf("Got connection: %d\n", connection);
        releaseConnection(connection);
        printf("Connection released\n");
    } else {
        printf("No more connections available\n");
    }
    return 0;
}