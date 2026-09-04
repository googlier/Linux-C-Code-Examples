#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int id;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *get_connection_pool() {
    static ConnectionPool pool = {0};
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = (Connection *)malloc(sizeof(Connection));
            pool.connections[i]->id = i + 1;
        }
        pool.count = MAX_CONNECTIONS;
        initialized = 1;
    }
    return &pool;
}

Connection *get_connection() {
    ConnectionPool *pool = get_connection_pool();
    if (pool->count == 0) {
        return NULL;
    }
    Connection *conn = pool->connections[--pool->count];
    return conn;
}

void release_connection(Connection *conn) {
    ConnectionPool *pool = get_connection_pool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    }
}

// Problem: Implement a function that uses the Singleton design pattern to manage a pool of database connections
// The function should provide a connection when requested and release it back to the pool when done

int main() {
    srand(time(NULL));
    Connection *conn = get_connection();
    if (conn) {
        printf("Connection ID: %d\n", conn->id);
        release_connection(conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}