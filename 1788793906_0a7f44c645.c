#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connection_id;
    int is_connected;
} Connection;

typedef struct {
    Connection *connections;
    int size;
    int count;
} ConnectionPool;

ConnectionPool* create_connection_pool() {
    ConnectionPool *pool = (ConnectionPool*) malloc(sizeof(ConnectionPool));
    pool->connections = (Connection*) malloc(MAX_CONNECTIONS * sizeof(Connection));
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        pool->connections[i].connection_id = i;
        pool->connections[i].is_connected = 0;
    }
    pool->size = MAX_CONNECTIONS;
    pool->count = 0;
    return pool;
}

Connection* get_connection(ConnectionPool *pool) {
    for (int i = 0; i < pool->size; i++) {
        if (!pool->connections[i].is_connected) {
            pool->connections[i].is_connected = 1;
            pool->count++;
            return &(pool->connections[i]);
        }
    }
    return NULL;
}

void release_connection(ConnectionPool *pool, Connection *connection) {
    if (connection->is_connected) {
        connection->is_connected = 0;
        pool->count--;
    }
}

void destroy_connection_pool(ConnectionPool *pool) {
    free(pool->connections);
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = create_connection_pool();

    for (int i = 0; i < 10; i++) {
        Connection *conn = get_connection(pool);
        if (conn != NULL) {
            printf("Connection %d obtained\n", conn->connection_id);
            release_connection(pool, conn);
            printf("Connection %d released\n", conn->connection_id);
        } else {
            printf("No available connections\n");
        }
    }

    destroy_connection_pool(pool);
    return 0;
}