#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5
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
    if (pool->count >= MAX_CONNECTIONS) {
        return -1;
    }
    int connection = rand() % 100;
    pool->connections[pool->count++] = connection;
    return connection;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int connections[10];
    for (int i = 0; i < 10; i++) {
        connections[i] = getConnection();
        if (connections[i] == -1) {
            printf("No more connections available\n");
        } else {
            printf("Connection %d obtained\n", connections[i]);
        }
    }

    for (int i = 0; i < 10; i++) {
        releaseConnection(connections[i]);
        printf("Connection %d released\n", connections[i]);
    }

    return 0;
}