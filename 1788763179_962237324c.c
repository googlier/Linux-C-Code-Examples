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
    static ConnectionPool pool;
    if (pool.count == 0) {
        srand(time(0));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = rand() % 100;
        }
        pool.count = MAX_CONNECTIONS;
    }
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count == 0) {
        return -1; // No connections available
    }
    int conn = pool->connections[--pool->count];
    return conn;
}

void returnConnection(int conn) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

int main() {
    int conn1 = getConnection();
    printf("Connection 1: %d\n", conn1);

    int conn2 = getConnection();
    printf("Connection 2: %d\n", conn2);

    returnConnection(conn1);
    printf("Returned Connection 1\n");

    int conn3 = getConnection();
    printf("Connection 3: %d\n", conn3);

    return 0;
}