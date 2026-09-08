#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = {0};
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++] = rand() % 100;
    } else {
        printf("Connection pool is full\n");
        return -1;
    }
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    int i;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[--pool->count];
            return;
        }
    }
    printf("Connection not found in pool\n");
}

int main() {
    srand(time(NULL));

    int conn1 = getConnection();
    int conn2 = getConnection();
    int conn3 = getConnection();

    printf("Connection 1: %d\n", conn1);
    printf("Connection 2: %d\n", conn2);
    printf("Connection 3: %d\n", conn3);

    releaseConnection(conn1);
    releaseConnection(conn2);

    int conn4 = getConnection();
    printf("Connection 4: %d\n", conn4);

    releaseConnection(conn3);
    releaseConnection(conn4);

    return 0;
}