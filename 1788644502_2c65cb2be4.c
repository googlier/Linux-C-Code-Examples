#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    char name[20];
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->count = 0;
    return pool;
}

void addConnection(ConnectionPool *pool, Connection *conn) {
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

Connection *getConnection(ConnectionPool *pool) {
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return NULL;
}

void freeConnectionPool(ConnectionPool *pool) {
    for (int i = 0; i < pool->count; i++) {
        free(pool->connections[i]);
    }
    free(pool);
}

int main() {
    srand(time(NULL));

    ConnectionPool *pool = createConnectionPool();

    for (int i = 0; i < 15; i++) {
        Connection *conn = (Connection *)malloc(sizeof(Connection));
        conn->id = i;
        snprintf(conn->name, sizeof(conn->name), "Connection%d", i);
        addConnection(pool, conn);
    }

    for (int i = 0; i < 15; i++) {
        Connection *conn = getConnection(pool);
        if (conn) {
            printf("Connection ID: %d, Name: %s\n", conn->id, conn->name);
        } else {
            printf("No available connections\n");
        }
    }

    freeConnectionPool(pool);

    return 0;
}