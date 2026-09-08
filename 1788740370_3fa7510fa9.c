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
        pool->count = 0;
        srand(time(NULL));
    }
    return pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = rand() % 100;
        return pool->connections[pool->count++];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

int main() {
    int conn1 = getConnection();
    int conn2 = getConnection();
    printf("Connection 1: %d\n", conn1);
    printf("Connection 2: %d\n", conn2);
    releaseConnection(conn1);
    int conn3 = getConnection();
    printf("Connection 3 after releasing 1: %d\n", conn3);
    return 0;
}