#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count == MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    int id = pool->count++;
    pool->connections[id] = id;
    return id;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    int index = -1;
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        pool->connections[index] = pool->connections[--pool->count];
    }
}

int main() {
    srand(time(NULL));
    int connections[MAX_CONNECTIONS] = {0};
    int connectionCount = 0;

    for (int i = 0; i < 20; i++) {
        int id = getConnection();
        if (id != -1) {
            connections[connectionCount++] = id;
            printf("Connection %d acquired\n", id);
        } else {
            printf("No more connections available\n");
        }
    }

    for (int i = 0; i < connectionCount; i++) {
        releaseConnection(connections[i]);
        printf("Connection %d released\n", connections[i]);
    }

    return 0;
}