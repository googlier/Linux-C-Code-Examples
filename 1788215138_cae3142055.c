#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int status;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *create_connection_pool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->count = 0;
    return pool;
}

int get_connection(ConnectionPool *pool) {
    if (pool->count < MAX_CONNECTIONS) {
        Connection *conn = (Connection *)malloc(sizeof(Connection));
        conn->id = pool->count;
        conn->status = 1;
        pool->connections[pool->count] = conn;
        pool->count++;
        return conn->id;
    }
    return -1;
}

void release_connection(ConnectionPool *pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i]->id == id) {
            free(pool->connections[i]);
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

void destroy_connection_pool(ConnectionPool *pool) {
    for (int i = 0; i < pool->count; i++) {
        free(pool->connections[i]);
    }
    free(pool);
}

int main() {
    srand(time(NULL));

    ConnectionPool *pool = create_connection_pool();
    int id = get_connection(pool);
    if (id != -1) {
        printf("Connection %d acquired\n", id);
        release_connection(pool, id);
        printf("Connection %d released\n", id);
    } else {
        printf("No available connections\n");
    }
    destroy_connection_pool(pool);

    return 0;
}