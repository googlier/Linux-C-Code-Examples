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
    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count >= MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return -1;
    }
    pool->connections[pool->count++] = rand() % 1000;
    return pool->connections[pool->count - 1];
}

void releaseConnection(int conn) {
    ConnectionPool* pool = getInstance();
    int i, found = 0;
    for (i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            found = 1;
            break;
        }
    }
    if (found) {
        pool->connections[i] = pool->connections[--pool->count];
    } else {
        printf("Connection not found\n");
    }
}

int main() {
    srand(time(NULL));
    printf("Connection 1: %d\n", getConnection());
    printf("Connection 2: %d\n", getConnection());
    releaseConnection(getConnection());
    printf("Connection 3: %d\n", getConnection());
    return 0;
}