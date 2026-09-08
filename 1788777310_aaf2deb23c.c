#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int active;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* createConnectionPool() {
    ConnectionPool* pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->count = 0;
    return pool;
}

Connection* getConnection(ConnectionPool* pool) {
    if (pool->count < MAX_CONNECTIONS) {
        Connection* conn = &pool->connections[pool->count++];
        conn->id = pool->count;
        conn->active = 1;
        return conn;
    }
    return NULL;
}

void releaseConnection(ConnectionPool* pool, Connection* conn) {
    if (conn->active) {
        conn->active = 0;
        pool->count--;
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool* pool = createConnectionPool();

    for (int i = 0; i < 15; i++) {
        Connection* conn = getConnection(pool);
        if (conn) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
        // Simulate usage
        sleep(rand() % 2);
        if (conn) {
            releaseConnection(pool, conn);
        }
    }

    free(pool);
    return 0;
}