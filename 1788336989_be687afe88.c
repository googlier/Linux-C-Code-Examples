#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionPool {
    int size;
    Connection *connections[MAX_CONNECTIONS];
} ConnectionPool;

Connection *create_connection(int id) {
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

ConnectionPool *create_connection_pool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->size = 0;
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        pool->connections[i] = create_connection(i);
    }
    return pool;
}

Connection *get_connection(ConnectionPool *pool) {
    if (pool->size > 0) {
        Connection *conn = pool->connections[pool->size - 1];
        pool->size--;
        return conn;
    }
    return NULL;
}

void release_connection(ConnectionPool *pool, Connection *conn) {
    if (pool->size < MAX_CONNECTIONS) {
        pool->connections[pool->size] = conn;
        pool->size++;
    }
}

void free_connection(Connection *conn) {
    free(conn);
}

void free_connection_pool(ConnectionPool *pool) {
    for (int i = 0; i < pool->size; i++) {
        free_connection(pool->connections[i]);
    }
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = create_connection_pool();
    Connection *conn = get_connection(pool);
    if (conn) {
        printf("Connection ID: %d\n", conn->id);
        release_connection(pool, conn);
    } else {
        printf("No available connections\n");
    }
    free_connection_pool(pool);
    return 0;
}