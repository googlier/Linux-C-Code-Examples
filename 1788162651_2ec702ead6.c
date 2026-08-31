#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int in_use;
} Connection;

typedef struct {
    Connection *connections;
    int count;
    int next_id;
} ConnectionPool;

ConnectionPool *create_pool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->connections = (Connection *)malloc(MAX_CONNECTIONS * sizeof(Connection));
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        pool->connections[i].id = i;
        pool->connections[i].in_use = 0;
    }
    pool->count = 0;
    pool->next_id = 0;
    return pool;
}

Connection *get_connection(ConnectionPool *pool) {
    if (pool->count == MAX_CONNECTIONS) {
        return NULL;
    }
    int id = pool->next_id;
    pool->connections[id].in_use = 1;
    pool->count++;
    pool->next_id = (pool->next_id + 1) % MAX_CONNECTIONS;
    return &pool->connections[id];
}

void release_connection(ConnectionPool *pool, int id) {
    if (id < 0 || id >= MAX_CONNECTIONS || !pool->connections[id].in_use) {
        return;
    }
    pool->connections[id].in_use = 0;
    pool->count--;
}

void destroy_pool(ConnectionPool *pool) {
    free(pool->connections);
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = create_pool();
    Connection *conn = get_connection(pool);
    if (conn != NULL) {
        printf("Connection ID: %d\n", conn->id);
        release_connection(pool, conn->id);
    }
    destroy_pool(pool);
    return 0;
}