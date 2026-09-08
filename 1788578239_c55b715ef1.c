#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;

    if (!initialized) {
        memset(&instance, 0, sizeof(instance));
        initialized = 1;
    }

    return &instance;
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        return pool->connections[pool->count++];
    }
    return -1;
}

void releaseConnection(int conn) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int conn1 = getConnection();
    printf("Connection 1: %d\n", conn1);

    int conn2 = getConnection();
    printf("Connection 2: %d\n", conn2);

    releaseConnection(conn1);
    printf("Connection 1 released\n");

    int conn3 = getConnection();
    printf("Connection 3: %d\n", conn3);

    return 0;
}