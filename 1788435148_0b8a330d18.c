#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int is_in_use;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int next_id;
} ConnectionPool;

ConnectionPool* create_connection_pool() {
    ConnectionPool *pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->next_id = 0;
    for(int i = 0; i < MAX_CONNECTIONS; i++) {
        pool->connections[i].id = i;
        pool->connections[i].is_in_use = 0;
    }
    return pool;
}

Connection* get_connection(ConnectionPool *pool) {
    if(pool->next_id >= MAX_CONNECTIONS) return NULL;
    Connection *conn = &pool->connections[pool->next_id++];
    conn->is_in_use = 1;
    return conn;
}

void release_connection(ConnectionPool *pool, Connection *conn) {
    conn->is_in_use = 0;
    pool->next_id--;
}

int main() {
    srand(time(0));
    ConnectionPool *pool = create_connection_pool();
    
    for(int i = 0; i < 10; i++) {
        Connection *conn = get_connection(pool);
        if(conn) {
            printf("Connection %d allocated\n", conn->id);
            // Simulate some operations
            sleep(rand() % 2);
            release_connection(pool, conn);
            printf("Connection %d released\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    
    free(pool);
    return 0;
}