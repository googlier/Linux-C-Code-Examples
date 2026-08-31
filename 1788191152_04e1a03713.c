#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool instance;
    instance.count = 0;
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    } else {
        printf("No more connections available\n");
        return -1;
    }
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    int found = 0;
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connection) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Connection not found\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 150; i++) {
        int connection = getConnection();
        if (connection != -1) {
            printf("Connection %d allocated\n", connection);
            releaseConnection(connection);
            printf("Connection %d released\n", connection);
        }
    }

    return 0;
}